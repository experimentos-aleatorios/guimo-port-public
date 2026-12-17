/* hal_rec.c -- Deterministic playtest recorder & frame-by-frame replayer.
 *
 * Captures every source of non-determinism in Guimo:
 *   1. Full RNG state: 32-bit seed (applied to both guimo_djgpp_srand and libc
 *      srand), the full 64 KiB g_7512c[16384] lookup table, and g_8512c cursor.
 *   2. Exact guimo_hal_ticks_ms() timeline (RLE-compressed for compact files).
 *   3. Exact keyboard make/break events stamped by poll sequence number.
 *   4. Per-frame VRAM CRC32 + g_8512c RNG cursor checkpoints for automatic
 *      divergence detection during replay.
 *   5. Optional GUIMO.SET 152-byte snapshot at recording start.
 *
 * Uses raw POSIX fd writes with immediate flushing so even a mid-playtest
 * SIGSEGV preserves the full recording up to the exact crash instruction.
 */
#define _POSIX_C_SOURCE 200809L

#include "guimo_rec.h"
#include "guimo_engine.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

extern void guimo_djgpp_srand(uint32_t seed);
extern int32_t guimo_djgpp_rand(void);

#define GREC_MAGIC "GREC0001"
#define GREC_VERSION 1u

enum {
    GREC_EV_TICK  = 1u,
    GREC_EV_KEY   = 2u,
    GREC_EV_QUIT  = 3u,
    GREC_EV_FRAME = 4u
};

typedef struct GrecHeader {
    char     magic[8];
    uint32_t version;
    uint32_t rng_seed;
    int32_t  rng_cursor_init;
    uint32_t has_guimo_set;
    uint8_t  guimo_set[152];
    int32_t  rng_table[16384];
} GrecHeader;

typedef struct GrecTickRun {
    uint64_t ticks_ms;
    uint32_t count;
} GrecTickRun;

typedef struct GrecKeyEv {
    uint64_t poll_seq;
    uint8_t  scancode;
    uint8_t  down;
} GrecKeyEv;

typedef struct GrecFrameEv {
    uint32_t frame_num;
    uint32_t vram_crc32;
    int32_t  rng_cursor;
    uint64_t ticks_ms;
} GrecFrameEv;

static int      g_mode = 0; /* 0=off, 1=record, 2=replay */
static bool     g_realtime = false;
static int      g_rec_fd = -1;
static uint64_t g_poll_seq = 0;
static uint64_t g_last_ticks_ms = 0;

/* Pending RLE tick run while recording */
static bool     g_tick_pending = false;
static uint64_t g_tick_val = 0;
static uint32_t g_tick_cnt = 0;

/* Replay buffers */
static GrecTickRun *g_rep_ticks = NULL;
static size_t       g_rep_ticks_len = 0;
static size_t       g_rep_ticks_idx = 0;
static uint32_t     g_rep_ticks_rem = 0;

static GrecKeyEv   *g_rep_keys = NULL;
static size_t       g_rep_keys_len = 0;
static size_t       g_rep_keys_idx = 0;

static GrecFrameEv *g_rep_frames = NULL;
static size_t       g_rep_frames_len = 0;
static size_t       g_rep_frames_idx = 0;

static bool         g_rep_has_quit = false;
static uint64_t     g_rep_quit_poll = 0;

static uint32_t     g_frames_checked = 0;
static uint32_t     g_crc_mismatches = 0;
static uint32_t     g_rng_mismatches = 0;

static void write_all_fd(int fd, const void *buf, size_t n)
{
    const uint8_t *p = (const uint8_t *)buf;
    while (n > 0) {
        ssize_t w = write(fd, p, n);
        if (w <= 0)
            break;
        p += (size_t)w;
        n -= (size_t)w;
    }
}

static void rec_flush_pending_tick(void)
{
    if (g_rec_fd < 0 || !g_tick_pending)
        return;
    uint8_t pkt[1 + 8 + 4];
    pkt[0] = GREC_EV_TICK;
    memcpy(pkt + 1, &g_tick_val, 8);
    memcpy(pkt + 9, &g_tick_cnt, 4);
    write_all_fd(g_rec_fd, pkt, sizeof(pkt));
    g_tick_pending = false;
    g_tick_cnt = 0;
}

static void reset_replay_buffers(void)
{
    free(g_rep_ticks);  g_rep_ticks = NULL;  g_rep_ticks_len = 0;  g_rep_ticks_idx = 0;  g_rep_ticks_rem = 0;
    free(g_rep_keys);   g_rep_keys = NULL;   g_rep_keys_len = 0;   g_rep_keys_idx = 0;
    free(g_rep_frames); g_rep_frames = NULL; g_rep_frames_len = 0; g_rep_frames_idx = 0;
    g_rep_has_quit = false;
    g_rep_quit_poll = 0;
    g_frames_checked = 0;
    g_crc_mismatches = 0;
    g_rng_mismatches = 0;
}

bool guimo_rec_start_record(const char *path, uint32_t rng_seed)
{
    if (!path || !*path)
        return false;
    guimo_rec_stop();

    /* Deterministic RNG seeding for both DJGPP LCG and libc rand() */
    srand(rng_seed);
    guimo_djgpp_srand(rng_seed);
    for (int i = 0; i < 16384; i++)
        g_7512c[i] = guimo_djgpp_rand() % 0xfffffff;
    g_8512c = 0;

    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        fprintf(stderr, "guimo_rec: failed to open '%s' for recording: %s\n",
                path, strerror(errno));
        return false;
    }

    GrecHeader *hdr = (GrecHeader *)calloc(1, sizeof(GrecHeader));
    if (!hdr) {
        close(fd);
        return false;
    }
    memcpy(hdr->magic, GREC_MAGIC, 8);
    hdr->version = GREC_VERSION;
    hdr->rng_seed = rng_seed;
    hdr->rng_cursor_init = g_8512c;
    memcpy(hdr->rng_table, g_7512c, sizeof(hdr->rng_table));

    /* Snapshot GUIMO.SET if present in current working directory */
    FILE *set_fp = fopen("GUIMO.SET", "rb");
    if (!set_fp)
        set_fp = fopen("guimo.set", "rb");
    if (set_fp) {
        if (fread(hdr->guimo_set, 1, sizeof(hdr->guimo_set), set_fp) == sizeof(hdr->guimo_set))
            hdr->has_guimo_set = 1u;
        fclose(set_fp);
    }

    write_all_fd(fd, hdr, sizeof(GrecHeader));
    free(hdr);

    g_rec_fd = fd;
    g_mode = 1;
    g_realtime = false;
    g_poll_seq = 0;
    g_last_ticks_ms = 0;
    g_tick_pending = false;
    g_tick_val = 0;
    g_tick_cnt = 0;
    fprintf(stderr, "guimo_rec: RECORDING to '%s' (rng_seed=0x%08x)\n", path, rng_seed);
    return true;
}

bool guimo_rec_start_replay(const char *path, bool realtime)
{
    if (!path || !*path)
        return false;
    guimo_rec_stop();

    FILE *fp = fopen(path, "rb");
    if (!fp) {
        fprintf(stderr, "guimo_rec: failed to open '%s' for replay: %s\n",
                path, strerror(errno));
        return false;
    }

    GrecHeader *hdr = (GrecHeader *)calloc(1, sizeof(GrecHeader));
    if (!hdr) {
        fclose(fp);
        return false;
    }
    if (fread(hdr, 1, sizeof(GrecHeader), fp) != sizeof(GrecHeader) ||
        memcmp(hdr->magic, GREC_MAGIC, 8) != 0 ||
        hdr->version != GREC_VERSION) {
        fprintf(stderr, "guimo_rec: invalid or corrupt recording header in '%s'\n", path);
        free(hdr);
        fclose(fp);
        return false;
    }

    /* Restore exact RNG seed, 64 KiB g_7512c table, and g_8512c cursor */
    srand(hdr->rng_seed);
    guimo_djgpp_srand(hdr->rng_seed);
    memcpy(g_7512c, hdr->rng_table, sizeof(hdr->rng_table));
    g_8512c = hdr->rng_cursor_init;

    /* Restore GUIMO.SET snapshot if recorded */
    if (hdr->has_guimo_set) {
        FILE *set_fp = fopen("GUIMO.SET", "wb");
        if (set_fp) {
            fwrite(hdr->guimo_set, 1, sizeof(hdr->guimo_set), set_fp);
            fclose(set_fp);
        }
    }
    uint32_t seed_logged = hdr->rng_seed;
    free(hdr);

    /* Load event stream into memory */
    size_t ticks_cap = 256, keys_cap = 256, frames_cap = 256;
    g_rep_ticks  = (GrecTickRun *)malloc(ticks_cap * sizeof(GrecTickRun));
    g_rep_keys   = (GrecKeyEv *)malloc(keys_cap * sizeof(GrecKeyEv));
    g_rep_frames = (GrecFrameEv *)malloc(frames_cap * sizeof(GrecFrameEv));
    if (!g_rep_ticks || !g_rep_keys || !g_rep_frames) {
        fclose(fp);
        reset_replay_buffers();
        return false;
    }

    for (;;) {
        int tag = fgetc(fp);
        if (tag == EOF)
            break;
        if (tag == (int)GREC_EV_TICK) {
            uint8_t buf[12];
            if (fread(buf, 1, sizeof(buf), fp) != sizeof(buf))
                break;
            if (g_rep_ticks_len == ticks_cap) {
                ticks_cap *= 2;
                GrecTickRun *nt = (GrecTickRun *)realloc(g_rep_ticks, ticks_cap * sizeof(GrecTickRun));
                if (!nt) break;
                g_rep_ticks = nt;
            }
            memcpy(&g_rep_ticks[g_rep_ticks_len].ticks_ms, buf, 8);
            memcpy(&g_rep_ticks[g_rep_ticks_len].count, buf + 8, 4);
            g_rep_ticks_len++;
        } else if (tag == (int)GREC_EV_KEY) {
            uint8_t buf[10];
            if (fread(buf, 1, sizeof(buf), fp) != sizeof(buf))
                break;
            if (g_rep_keys_len == keys_cap) {
                keys_cap *= 2;
                GrecKeyEv *nk = (GrecKeyEv *)realloc(g_rep_keys, keys_cap * sizeof(GrecKeyEv));
                if (!nk) break;
                g_rep_keys = nk;
            }
            memcpy(&g_rep_keys[g_rep_keys_len].poll_seq, buf, 8);
            g_rep_keys[g_rep_keys_len].scancode = buf[8];
            g_rep_keys[g_rep_keys_len].down = buf[9];
            g_rep_keys_len++;
        } else if (tag == (int)GREC_EV_QUIT) {
            uint8_t buf[8];
            if (fread(buf, 1, sizeof(buf), fp) != sizeof(buf))
                break;
            g_rep_has_quit = true;
            memcpy(&g_rep_quit_poll, buf, 8);
        } else if (tag == (int)GREC_EV_FRAME) {
            uint8_t buf[20];
            if (fread(buf, 1, sizeof(buf), fp) != sizeof(buf))
                break;
            if (g_rep_frames_len == frames_cap) {
                frames_cap *= 2;
                GrecFrameEv *nf = (GrecFrameEv *)realloc(g_rep_frames, frames_cap * sizeof(GrecFrameEv));
                if (!nf) break;
                g_rep_frames = nf;
            }
            memcpy(&g_rep_frames[g_rep_frames_len].frame_num, buf, 4);
            memcpy(&g_rep_frames[g_rep_frames_len].vram_crc32, buf + 4, 4);
            memcpy(&g_rep_frames[g_rep_frames_len].rng_cursor, buf + 8, 4);
            memcpy(&g_rep_frames[g_rep_frames_len].ticks_ms, buf + 12, 8);
            g_rep_frames_len++;
        } else {
            break;
        }
    }
    fclose(fp);

    g_rep_ticks_idx = 0;
    g_rep_ticks_rem = (g_rep_ticks_len > 0) ? g_rep_ticks[0].count : 0;
    g_rep_keys_idx = 0;
    g_rep_frames_idx = 0;
    g_poll_seq = 0;
    g_last_ticks_ms = 0;
    g_mode = 2;
    g_realtime = realtime;

    fprintf(stderr,
            "guimo_rec: REPLAYING '%s' (rng_seed=0x%08x, frames=%zu, keys=%zu, tick_runs=%zu, quit=%d)\n",
            path, seed_logged, g_rep_frames_len, g_rep_keys_len, g_rep_ticks_len,
            g_rep_has_quit ? 1 : 0);
    return true;
}

void guimo_rec_flush_crash(void)
{
    if (g_mode == 1 && g_rec_fd >= 0) {
        rec_flush_pending_tick();
        (void)fsync(g_rec_fd);
    }
}

void guimo_rec_stop(void)
{
    if (g_mode == 1 && g_rec_fd >= 0) {
        rec_flush_pending_tick();
        (void)fsync(g_rec_fd);
        close(g_rec_fd);
        g_rec_fd = -1;
    } else if (g_mode == 2) {
        fprintf(stderr,
                "REPLAY_SUMMARY: frames=%u/%zu crc_mismatches=%u rng_mismatches=%u\n",
                g_frames_checked, g_rep_frames_len, g_crc_mismatches, g_rng_mismatches);
        reset_replay_buffers();
    }
    g_mode = 0;
    g_realtime = false;
}

bool guimo_rec_is_recording(void) { return g_mode == 1; }
bool guimo_rec_is_replaying(void) { return g_mode == 2; }
bool guimo_rec_is_realtime(void)  { return g_mode == 2 && g_realtime; }

uint64_t guimo_rec_ticks_ms(uint64_t live_ticks_ms)
{
    if (g_mode == 1) {
        g_last_ticks_ms = live_ticks_ms;
        if (g_tick_pending && g_tick_val == live_ticks_ms && g_tick_cnt < 0xFFFFFFFFu) {
            g_tick_cnt++;
        } else {
            rec_flush_pending_tick();
            g_tick_pending = true;
            g_tick_val = live_ticks_ms;
            g_tick_cnt = 1u;
        }
        return live_ticks_ms;
    }
    if (g_mode == 2) {
        while (g_rep_ticks_idx < g_rep_ticks_len && g_rep_ticks_rem == 0) {
            g_rep_ticks_idx++;
            if (g_rep_ticks_idx < g_rep_ticks_len)
                g_rep_ticks_rem = g_rep_ticks[g_rep_ticks_idx].count;
        }
        if (g_rep_ticks_idx < g_rep_ticks_len) {
            g_last_ticks_ms = g_rep_ticks[g_rep_ticks_idx].ticks_ms;
            g_rep_ticks_rem--;
            return g_last_ticks_ms;
        }
        g_last_ticks_ms++;
        return g_last_ticks_ms;
    }
    return live_ticks_ms;
}

void guimo_rec_poll_begin(void)
{
    if (g_mode != 0)
        g_poll_seq++;
}

void guimo_rec_record_key(uint8_t scancode, uint8_t down)
{
    if (g_mode != 1 || g_rec_fd < 0)
        return;
    rec_flush_pending_tick();
    uint8_t pkt[1 + 8 + 1 + 1];
    pkt[0] = GREC_EV_KEY;
    memcpy(pkt + 1, &g_poll_seq, 8);
    pkt[9] = scancode;
    pkt[10] = down;
    write_all_fd(g_rec_fd, pkt, sizeof(pkt));
}

void guimo_rec_record_quit(void)
{
    if (g_mode != 1 || g_rec_fd < 0)
        return;
    rec_flush_pending_tick();
    uint8_t pkt[1 + 8];
    pkt[0] = GREC_EV_QUIT;
    memcpy(pkt + 1, &g_poll_seq, 8);
    write_all_fd(g_rec_fd, pkt, sizeof(pkt));
    (void)fsync(g_rec_fd);
}

bool guimo_rec_replay_poll(uint8_t *keys_std, uint8_t *keys_ext, uint8_t *last_sc_out)
{
    if (g_mode != 2)
        return false;
    while (g_rep_keys_idx < g_rep_keys_len &&
           g_rep_keys[g_rep_keys_idx].poll_seq <= g_poll_seq) {
        uint8_t sc = g_rep_keys[g_rep_keys_idx].scancode;
        uint8_t dn = g_rep_keys[g_rep_keys_idx].down;
        if (sc) {
            if (keys_std) keys_std[sc] = dn;
            if (keys_ext) keys_ext[sc] = dn;
            if (last_sc_out) *last_sc_out = dn ? sc : (uint8_t)(sc | 0x80u);
        }
        g_rep_keys_idx++;
    }
    if (g_rep_has_quit && g_poll_seq >= g_rep_quit_poll)
        return true;
    return false;
}

bool guimo_rec_on_frame(uint32_t frame_num, uint32_t vram_crc32)
{
    if (g_mode == 1 && g_rec_fd >= 0) {
        rec_flush_pending_tick();
        uint8_t pkt[1 + 4 + 4 + 4 + 8];
        pkt[0] = GREC_EV_FRAME;
        memcpy(pkt + 1, &frame_num, 4);
        memcpy(pkt + 5, &vram_crc32, 4);
        memcpy(pkt + 9, &g_8512c, 4);
        memcpy(pkt + 13, &g_last_ticks_ms, 8);
        write_all_fd(g_rec_fd, pkt, sizeof(pkt));
        return false;
    }
    if (g_mode == 2) {
        if (g_rep_frames_idx < g_rep_frames_len) {
            const GrecFrameEv *ev = &g_rep_frames[g_rep_frames_idx];
            g_frames_checked++;
            if (ev->vram_crc32 != vram_crc32) {
                if (g_crc_mismatches == 0) {
                    fprintf(stderr,
                            "REPLAY_CRC_DIVERGENCE at frame=%u: expected=0x%08x got=0x%08x\n",
                            frame_num, ev->vram_crc32, vram_crc32);
                }
                g_crc_mismatches++;
            }
            if (ev->rng_cursor != g_8512c) {
                if (g_rng_mismatches == 0) {
                    fprintf(stderr,
                            "REPLAY_RNG_DIVERGENCE at frame=%u: expected_g_8512c=%d got=%d\n",
                            frame_num, ev->rng_cursor, g_8512c);
                }
                g_rng_mismatches++;
            }
            g_rep_frames_idx++;
        }
        if (g_rep_frames_idx >= g_rep_frames_len && !g_rep_has_quit) {
            bool ticks_done = (g_rep_ticks_idx >= g_rep_ticks_len) ||
                              (g_rep_ticks_idx + 1 == g_rep_ticks_len && g_rep_ticks_rem == 0);
            bool keys_done  = (g_rep_keys_idx >= g_rep_keys_len);
            if (ticks_done && keys_done)
                return true;
        }
    }
    return false;
}

void guimo_rec_get_stats(uint32_t *frames_checked, uint32_t *crc_mismatches,
                         uint32_t *rng_mismatches)
{
    if (frames_checked) *frames_checked = g_frames_checked;
    if (crc_mismatches) *crc_mismatches = g_crc_mismatches;
    if (rng_mismatches) *rng_mismatches = g_rng_mismatches;
}
