#include <stdint.h>
extern "C" {
extern unsigned char g_1d5e4[];
extern unsigned char g_28c58[];
extern unsigned char g_28e18[];
extern unsigned char g_29090[];
}
#include <string.h>

extern "C" {
extern int g_8512c;
extern int g_7512c[];
extern int g_8530c;
extern unsigned char g_85135;
extern unsigned char g_85149;
extern unsigned char g_8514d;
extern unsigned char g_85165;
extern unsigned char g_8516f;
extern unsigned char g_85bf1[];

extern char g_4646d[];
extern char g_4685d[];
extern char g_46863[];
extern char g_4686b[];
extern char g_46870[];
extern char g_46878[];
extern char g_46880[];
extern char g_4695e[];
extern char g_469d9[];
extern char g_469e0[];
extern char g_469eb[];
extern char g_469f6[];
extern char g_469fc[];
extern char g_46a02[];
extern char g_46a14[];
extern char g_46a1c[];
extern char g_46a25[];
extern char g_46a33[];
extern char g_46a3a[];
extern char g_46a42[];
extern char g_46a51[];
extern char g_46a57[];
extern char g_46a5e[];
extern char g_46a6b[];
extern char g_46a72[];
extern char g_46a7a[];
extern char g_46a87[];
extern char g_46a8c[];
extern char g_46a92[];
extern char g_46a9c[];
extern char g_46aa6[];
extern char g_46ab9[];
extern char g_46ac5[];
extern char g_46ad5[];
extern char g_46ae2[];
extern char g_46af0[];
extern char g_46afb[];
extern float g_46b0c;

extern void *g_667c0(int);
extern void g_9740(void *, void *, void *, void *, void *, void *);
extern void g_1d3f4(void *);
extern void g_247f8(void *);
extern void g_27c38(void *);
extern void g_1c900(void *);
extern int g_38d0(void *, char *);
extern void g_3a70(void *);
extern void g_3aa0(void *);
extern void g_3b10(void *);
extern void g_4220(void *);
extern void g_4550(void *, int);
extern void g_4630(void *, int);
extern void g_4770(void *);
extern int g_50fc(void *, char *, void *);
extern void g_5efc(void *);
extern void g_614c(void *);
extern void g_61cc(void *, int, int);
extern void g_626c(void *, int);
extern void g_64ac(void *);
extern void g_6aac(void *);
extern void g_6bcc(void *, int);
extern void g_6dfc(void *, int);
extern void g_702c(void *, int);
extern void g_7a4c(void *, int);
extern void g_844c(void *, int);
extern void g_8f2c(void *);
extern void g_91e4(void *);
extern void g_9234(void *);
extern int g_42660(void *);
extern int g_46720(void *);
extern void g_48c20(void *);
extern void g_491d0(void *);
extern void g_49840(void *, void *, int, int, int);
extern void g_49da0(void *);
extern void g_49e30(void *);
extern void g_4a440(void *, int);
extern void g_4a8f0(void *, void *);
extern void g_4a9f0(void *, int);
extern int g_4b160(void *);
extern void g_4b4d0(void *, void *);
extern void g_4bca0(void *, char *, int, int);
extern void g_4be20(void *, char *);
extern void g_4bed0(void *, int);
extern int g_5d950(void *, char *);
extern void g_5d990(void *);
extern void g_5d9e0(void *, int);
extern void g_5da90(void *);
extern void g_5dab0(void *);
extern int g_5db00(void *, int, char *);
extern void g_5dbc0(void *, int);
extern void g_5dc70(void *, int, int, int);
extern void g_5de40(void *);
extern void g_65438(void);
extern int g_65448(void);
extern void g_654a8(int);
extern int g_654f8(void);
extern void g_65508(int);
extern void g_65e80(int, int *, int *, int *, int *, int *, int *);
extern void g_67484(char *, char *);
extern void g_67bfc(char *, char *, ...);
extern void g_6810c(char *, char *);
extern double g_68150(double);
extern int g_68784(void);
extern int g_687e4(void);
extern void guimo_hal_overscan_begin_frame(int map_w_tiles, int map_h_tiles, int cam_x, int cam_y);
extern int  guimo_hal_overscan_active(void);
extern int  guimo_hal_overscan_get_target(unsigned char **out_buf, int *out_w, int *out_h,
                                          int *out_x0, int *out_y0);
extern void guimo_hal_overscan_set_suspend(int suspend);
extern void guimo_hal_clear_viewport_320x192(unsigned char *dst, int stride);
extern void guimo_hal_overscan_capture_minimap(const unsigned char *src, int stride);
extern double guimo_hal_get_speed(void);
extern bool guimo_hal_is_paced_window(void);
extern bool guimo_hal_use_interp(void);
extern bool guimo_hal_is_invincible(void);
extern bool guimo_hal_is_instant_clear(void);
extern int guimo_hal_get_refresh_hz(void);
extern uint64_t guimo_hal_now_us(void);
extern int guimo_interp_draw_only;
extern void guimo_hal_note_stage_step(int steps, int elapsed_ms);
extern void guimo_hal_hires_end_screen(void);
extern bool guimo_hal_hires_font_available(void);
extern void guimo_hal_hires_text_begin(int virt_w, int virt_h);
extern bool guimo_hal_hires_stage_bg_begin(const char *asset_name);
extern void guimo_hal_hires_stage_preload(const char *bg_name, const char *tile_prefix, int num_banks);
extern void guimo_hal_hires_stage_bg_disable_frame(void);
extern bool guimo_hal_hires_tiles_begin(const char *stage_prefix, int num_banks);
extern bool guimo_hal_hires_tiles_active(void);
extern void guimo_hal_hires_tiles_clear_frame(int virt_w, int virt_h,
                                              int clip_x, int clip_y,
                                              int clip_w, int clip_h);
extern void guimo_hal_hires_tiles_begin_hud_layer(void);
extern void guimo_hal_hires_tiles_end_hud_layer(void);
extern void guimo_hal_hires_tiles_capture_vga_hud(const unsigned char *src, int stride);
}

#define RAND_12C() ((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0]))

struct Config {
    int detail;
    int f04;
    int music;
    int sfx;
    int f10;
    int difficulty;
};

struct GameInfo {
    int level;
    int status;
    int score;
};

struct Actor {
    char pad00[0x20];
    int f20;
    int f24;
    char pad28[0x40 - 0x28];
    int f40;
    int f44;
    int f48;
    char pad4c[0xc];
    int f58;
};

struct Node {
    Node *prev;
    unsigned int f04;
    unsigned int f08;
    int f0c;
    int f10;
    Actor *obj;
    Node *next;
};

struct World {
    char pad00[0xc];
    int f0c;
    int f10;
    char pad14[0x15d8 - 0x14];
    int f15d8;
    char pad15dc[0x161c - 0x15dc];
    int f161c;
    char pad1620[0x167c - 0x1620];
    int f167c;
    char pad1680[0x16e4 - 0x1680];
    int f16e4;
    char pad16e8[0x170c - 0x16e8];
    int f170c;
    char pad1710[0x1728 - 0x1710];
    int f1728;
    char pad172c[0x173c - 0x172c];
    int f173c;
    char pad1740[0x31c4 - 0x1740];
    int f31c4;
    char pad31c8[0x1f548 - 0x31c8];
    int f1f548[5];
    char pad1f55c[0x1f57c - 0x1f55c];
    Node *f1f57c;
    Node *f1f580;
    char pad1f584[0x8];
    Node *f1f58c;
    Node *f1f590;
    Node *f1f594;
    char pad1f598[0x1f5b0 - 0x1f598];
    int f1f5b0;
    int f1f5b4;
    int f1f5b8;
    int f1f5bc;
    float f1f5c0;
    int f1f5c4;
    int f1f5c8;
    int f1f5cc;
    int f1f5d0;
    int f1f5d4;
    char pad1f5d8[0x10];
    Config *f1f5e8;
    int f1f5ec;
    char pad1f5f0[0x10];
    char f1f600[0x30];
    int f1f630;
    char pad1f634[0x40];
    int f1f674;
    char pad1f678[0x1f788 - 0x1f678];
    int f1f788;
    char pad1f78c[0x8];
    void *f1f794;
    int *f1f798;
    void *f1f79c;
    int f1f7a0;
};

static inline int load_wavs(World *w)
{
    const char *wavs[5];
    char tmp[48];
    int i;

    wavs[0] = g_4685d;
    wavs[1] = g_46863;
    wavs[2] = g_4686b;
    wavs[3] = g_46870;
    wavs[4] = g_46878;
    if (w->f1f5e8->sfx == 0 && w->f1f630 != 0)
        return 1;
    for (i = 0; i <= 4; i++) {
        g_67bfc(tmp, g_46880, g_4646d, wavs[i]);
        if (g_5db00(w->f1f79c, w->f31c4, tmp) != 1)
            return 0;
        w->f1f548[i] = w->f31c4;
        w->f31c4++;
    }
    return 1;
}

static inline int load_mod(World *w)
{
    char tmp[48];

    if (w->f1f5e8->music == 0 && w->f1f630 != 0)
        return 1;
    g_67484(tmp, w->f1f600);
    g_6810c(tmp, g_4695e);
    if (g_5d950(w->f1f79c, tmp) != 1)
        return 0;
    return 1;
}

static inline void poll_joy(int *joy)
{
    int m0, m1, m2, m3, m4, m5;

    if (*joy == 1)
        g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
}

static inline void *init_enemy_247f8(void *o, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    g_9740(o, a1, a2, a3, a4, a5);
    *(int *)((char *)o + 0x1bc) = (uintptr_t)g_1d5e4;
    if (0) goto l1;
l1:
    g_1d3f4(o);
    if (0) goto l2;
l2:
    *(int *)((char *)o + 0x1bc) = (uintptr_t)g_28e18;
    g_247f8(o);
    if (0) goto l3;
l3:
    return o;
}

static inline void *init_boss_27c38(void *o, void *a1, void *a2, void *a3, void *a4, void *a5)
{
    g_9740(o, a1, a2, a3, a4, a5);
    *(int *)((char *)o + 0x1bc) = (uintptr_t)g_1d5e4;
    if (0) goto l1;
l1:
    g_1d3f4(o);
    if (0) goto l2;
l2:
    *(int *)((char *)o + 0x1bc) = (uintptr_t)g_29090;
    *(int *)((char *)o + 0x2a4) = 0;
    *(int *)((char *)o + 0x1bc) = (uintptr_t)g_28c58;
    g_27c38(o);
    if (0) goto l3;
l3:
    return o;
}

/* ---- Fixed-timestep render interpolation helpers (Option 2) ---- */
#define INTERP_HASH_SIZE 2048
#define INTERP_HASH_MASK (INTERP_HASH_SIZE - 1)
#define INTERP_MAX_SAVED 1024
#define INTERP_ACTOR_MAX_JUMP_FP (48 << 7)
#define INTERP_CAM_MAX_JUMP_FP   (64 << 7)

struct InterpPrevEntry {
    Actor *ptr;
    unsigned int gen;
    int id24;
    int x_fp;
    int y_fp;
};

struct InterpSavedActor {
    Actor *ptr;
    int x_fp;
    int y_fp;
};

struct InterpSavedCam {
    int cam_x_fp;
    int cam_y_fp;
    short cam_x;
    short cam_y;
    short cam_x2;
    short cam_y2;
    int active;
};

static InterpPrevEntry s_interp_prev[INTERP_HASH_SIZE];
static unsigned int s_interp_gen = 0;
static int s_prev_cam_x_fp = 0;
static int s_prev_cam_y_fp = 0;
static InterpSavedActor s_saved_actors[INTERP_MAX_SAVED];
static int s_saved_actor_count = 0;

static inline unsigned int interp_hash_ptr(Actor *a)
{
    return (unsigned int)(((uintptr_t)a * 2654435761u) >> 21) & INTERP_HASH_MASK;
}

static inline int interp_lerp_fp(int prev_v, int curr_v, int alpha_q12)
{
    int diff = curr_v - prev_v;
    int round = (diff >= 0) ? 2048 : -2048;
    return prev_v + (diff * alpha_q12 + round) / 4096;
}

static void interp_snapshot_prev(World *w)
{
    const char *surf = (const char *)&w->f1f7a0;
    s_prev_cam_x_fp = *(const int *)(surf + 0x660);
    s_prev_cam_y_fp = *(const int *)(surf + 0x664);

    if (++s_interp_gen == 0) {
        memset(s_interp_prev, 0, sizeof(s_interp_prev));
        s_interp_gen = 1;
    }

    int count = 0;
    for (Node *n = w->f1f594; n != 0 && count < INTERP_MAX_SAVED; n = n->prev, count++) {
        Actor *a = n->obj;
        if (!a)
            continue;
        unsigned int h = interp_hash_ptr(a);
        for (int probe = 0; probe < 32; probe++) {
            InterpPrevEntry *e = &s_interp_prev[(h + (unsigned int)probe) & INTERP_HASH_MASK];
            if (e->gen != s_interp_gen || e->ptr == a) {
                e->ptr = a;
                e->gen = s_interp_gen;
                e->id24 = a->f24;
                e->x_fp = a->f40;
                e->y_fp = a->f44;
                break;
            }
        }
    }
}

static const InterpPrevEntry *interp_lookup_prev(Actor *a)
{
    unsigned int h = interp_hash_ptr(a);
    for (int probe = 0; probe < 32; probe++) {
        const InterpPrevEntry *e = &s_interp_prev[(h + (unsigned int)probe) & INTERP_HASH_MASK];
        if (e->gen != s_interp_gen)
            return 0;
        if (e->ptr == a)
            return e;
    }
    return 0;
}

static void interp_apply_cam(World *w, int alpha_q12, InterpSavedCam *saved)
{
    char *surf = (char *)&w->f1f7a0;
    saved->cam_x_fp = *(int *)(surf + 0x660);
    saved->cam_y_fp = *(int *)(surf + 0x664);
    saved->cam_x    = *(short *)(surf + 0x668);
    saved->cam_y    = *(short *)(surf + 0x66a);
    saved->cam_x2   = *(short *)(surf + 0x66c);
    saved->cam_y2   = *(short *)(surf + 0x66e);
    saved->active   = 0;

    int dx = saved->cam_x_fp - s_prev_cam_x_fp;
    int dy = saved->cam_y_fp - s_prev_cam_y_fp;
    if (dx == 0 && dy == 0)
        return;
    if (dx < -INTERP_CAM_MAX_JUMP_FP || dx > INTERP_CAM_MAX_JUMP_FP ||
        dy < -INTERP_CAM_MAX_JUMP_FP || dy > INTERP_CAM_MAX_JUMP_FP)
        return;

    int ix = interp_lerp_fp(s_prev_cam_x_fp, saved->cam_x_fp, alpha_q12);
    int iy = interp_lerp_fp(s_prev_cam_y_fp, saved->cam_y_fp, alpha_q12);
    g_61cc(&w->f1f7a0, ix, iy);
    saved->active = 1;
}

static void interp_restore_cam(World *w, InterpSavedCam *saved)
{
    if (!saved->active)
        return;
    char *surf = (char *)&w->f1f7a0;
    *(int *)(surf + 0x660)   = saved->cam_x_fp;
    *(int *)(surf + 0x664)   = saved->cam_y_fp;
    *(short *)(surf + 0x668) = saved->cam_x;
    *(short *)(surf + 0x66a) = saved->cam_y;
    *(short *)(surf + 0x66c) = saved->cam_x2;
    *(short *)(surf + 0x66e) = saved->cam_y2;
    saved->active = 0;
}

static void interp_apply_actors(World *w, int alpha_q12)
{
    s_saved_actor_count = 0;
    int visited = 0;
    for (Node *n = w->f1f594; n != 0 && visited < INTERP_MAX_SAVED; n = n->prev, visited++) {
        Actor *a = n->obj;
        if (!a)
            continue;
        const InterpPrevEntry *e = interp_lookup_prev(a);
        if (!e || e->id24 != a->f24)
            continue;
        int dx = a->f40 - e->x_fp;
        int dy = a->f44 - e->y_fp;
        if (dx == 0 && dy == 0)
            continue;
        if (dx < -INTERP_ACTOR_MAX_JUMP_FP || dx > INTERP_ACTOR_MAX_JUMP_FP ||
            dy < -INTERP_ACTOR_MAX_JUMP_FP || dy > INTERP_ACTOR_MAX_JUMP_FP)
            continue;
        if (s_saved_actor_count < INTERP_MAX_SAVED) {
            s_saved_actors[s_saved_actor_count].ptr  = a;
            s_saved_actors[s_saved_actor_count].x_fp = a->f40;
            s_saved_actors[s_saved_actor_count].y_fp = a->f44;
            s_saved_actor_count++;
            a->f40 = interp_lerp_fp(e->x_fp, a->f40, alpha_q12);
            a->f44 = interp_lerp_fp(e->y_fp, a->f44, alpha_q12);
        }
    }
}

static void interp_restore_actors(void)
{
    for (int i = 0; i < s_saved_actor_count; i++) {
        s_saved_actors[i].ptr->f40 = s_saved_actors[i].x_fp;
        s_saved_actors[i].ptr->f44 = s_saved_actors[i].y_fp;
    }
    s_saved_actor_count = 0;
}

static const char *const s_hires_bg_names[6] = {
    "bg_setup", "bg_surface", "bg_forest",
    "bg_falls", "bg_castle", "bg_ship"
};
static const char *const s_hires_tile_prefixes[6] = {
    "tiles_setup", "tiles_surface", "tiles_forest",
    "tiles_falls", "tiles_castle", "tiles_ship"
};

static void hires_activate_stage(World *w, int level)
{
    if (level >= 0 && level <= 5) {
        guimo_hal_hires_stage_bg_begin(s_hires_bg_names[level]);
        int num_banks = *(const int *)((const char *)&w->f1f7a0 + 0x65c);
        guimo_hal_hires_tiles_begin(s_hires_tile_prefixes[level], num_banks);
    }
}

extern "C" int t_46b10(World *w, GameInfo *info, Config *cfg)
{
    char bufA[96];
    char bufB[256];
    int cheat_pos[4];
    char *cheats[4];
    int f10_held;
    int steps;
    int step_i;
    int first_frame;
    unsigned int spawn_x;
    unsigned int spawn_y;
    int i;
    char ch;
    int cheat_all_items;
    int boss_trigger;
    int boss_spawned;
    int first_tick;
    float frac_acc;
    double sim_acc;
    uint64_t prev_step_us;
    int interp_has_prev;

    f10_held = 0;
    first_frame = 1;
    sim_acc = 0.0;
    prev_step_us = 0;
    interp_has_prev = 0;
    guimo_interp_draw_only = 0;
    cheat_all_items = 0;
    cheats[0] = g_469d9;
    cheats[1] = g_469e0;
    cheats[2] = g_469eb;
    cheats[3] = g_469f6;
    boss_trigger = 0;
    boss_spawned = 0;

    switch (info->level) {
    case 0:
        memcpy(bufA, g_469fc, 6);
        memcpy(w->f1f600, g_4646d, 6);
        memcpy(bufB, g_46a02, 18);
        break;
    case 1:
        memcpy(bufA, g_46a14, 8);
        memcpy(w->f1f600, g_46a1c, 9);
        memcpy(bufB, g_46a25, 14);
        break;
    case 2:
        memcpy(bufA, g_46a33, 7);
        memcpy(w->f1f600, g_46a3a, 8);
        memcpy(bufB, g_46a42, 15);
        break;
    case 3:
        memcpy(bufA, g_46a51, 6);
        memcpy(w->f1f600, g_46a57, 7);
        memcpy(bufB, g_46a5e, 13);
        break;
    case 4:
        memcpy(bufA, g_46a6b, 7);
        memcpy(w->f1f600, g_46a72, 8);
        memcpy(bufB, g_46a7a, 13);
        break;
    case 5:
        memcpy(bufA, g_46a87, 5);
        memcpy(w->f1f600, g_46a8c, 6);
        memcpy(bufB, g_46a92, 10);
        break;
    }

    g_8530c = 0;
    w->f1f630 = info->level;
    g_6810c(w->f1f600, bufA);
    w->f1f5e8 = cfg;
    info->status = 3;
    g_5de40(w->f1f79c);
    if (g_46720(w) != 1)
        return 3;
    if (load_wavs(w) != 1)
        return 3;
    if (load_mod(w) == 0)
        return 3;
    if (g_50fc(&w->f1f7a0, w->f1f600, w->f1f794) != 1)
        return 2;
    {
        /* Preload hi-res stage BG + tile banks + adaptive guttered atlases WHILE
         * the "loading" screen is still visible (before fade-out), so GPU textures
         * upload during the fade-out and Stage Frame 1 appears with zero stall. */
        if (info->level >= 0 && info->level <= 5) {
            int num_banks = *(const int *)((const char *)&w->f1f7a0 + 0x65c);
            guimo_hal_hires_stage_preload(s_hires_bg_names[info->level],
                                          s_hires_tile_prefixes[info->level],
                                          num_banks);
        }
    }
    if (g_42660(w) != 1)
        return 3;
    if (g_38d0(&w->f1f7a0, g_46a9c) != 1)
        return 3;

    g_4550(&w->f1f7a0, 1);
    guimo_hal_hires_end_screen();
    g_4220(&w->f1f7a0);
    hires_activate_stage(w, info->level);
    g_5efc(&w->f1f7a0);
    g_5d990(w->f1f79c);
    g_5d9e0(w->f1f79c, w->f1f5e8->music);
    g_5dbc0(w->f1f79c, w->f1f5e8->sfx);
    if (w->f1f5e8->music == 0 && w->f1f630 == 0)
        g_5dab0(w->f1f79c);

    g_49da0(w);
    g_48c20(w);
    w->f1f674 = info->score;
    w->f1f57c->obj->f58 = info->score;
    w->f1f57c->obj->f58 /= 10;
    switch (w->f1f5e8->difficulty) {
    case 2:
        w->f1f57c->obj->f58 /= 2;
        break;
    case 3:
        w->f1f57c->obj->f58 /= 4;
        break;
    }

    g_4770(&w->f1f7a0);
    {
        int t = g_654f8();
        w->f1f5b8 = t;
        w->f1f5b4 = t;
    }
    w->f1f5b0 = 0;
    w->f1f5cc = w->f1f5b4;
    g_65438();
    first_tick = 1;
    frac_acc = 0.0f;
    int ms = 16;

restart_loop:
    if (guimo_hal_is_invincible() && w->f1f57c && w->f1f57c->obj)
        w->f1f57c->obj->f48 = -1;
    sim_acc = 0.0;
    prev_step_us = 0;
    interp_has_prev = 0;
    guimo_interp_draw_only = 0;
    do {
        int elapsed;
        double spd = guimo_hal_get_speed();
        bool use_interp = guimo_hal_use_interp();
        double alpha = 1.0;
        InterpSavedCam saved_cam;
        saved_cam.active = 0;

        if (first_tick == 1) {
            elapsed = 16;
            first_tick = 0;
        } else {
            elapsed = g_65448();
            g_65438();
        }
        if (use_interp) {
            /* Fixed-timestep simulation + render interpolation (Option 2):
             * Present locked 1:1 to hardware VSync while advancing exact 1997
             * physics at (62.5 * spd) Hz and interpolating camera + actors. */
            int refresh_hz = guimo_hal_get_refresh_hz();
            double vsync_us = 1000000.0 / (double)refresh_hz;
            double step_per_vsync = (62.5 * spd) / (double)refresh_hz;
            double diff_1to1 = step_per_vsync - 1.0;
            if (diff_1to1 < 0.0)
                diff_1to1 = -diff_1to1;
            uint64_t now_us = guimo_hal_now_us();

            if (first_frame == 1) {
                steps = 1;
                alpha = 1.0;
                sim_acc = 0.0;
                prev_step_us = 0;
                interp_has_prev = 0;
            } else if (diff_1to1 < 0.001) {
                /* Exact 1:1 lock (e.g. plain --smooth on 60 Hz): zero extra latency. */
                steps = 1;
                alpha = 1.0;
                sim_acc = 0.0;
                prev_step_us = now_us;
                interp_has_prev = 0;
            } else {
                if (prev_step_us == 0) {
                    sim_acc += step_per_vsync;
                } else {
                    uint64_t dt_us = (now_us >= prev_step_us) ? (now_us - prev_step_us) : 0;
                    if ((double)dt_us <= vsync_us * 1.6) {
                        /* Normal single VSync: advance by exact nominal step (no OS wake jitter). */
                        sim_acc += step_per_vsync;
                    } else {
                        int n_vsync = (int)((double)dt_us / vsync_us + 0.5);
                        if (n_vsync < 2)
                            n_vsync = 2;
                        if (n_vsync > 4)
                            n_vsync = 4;
                        sim_acc += step_per_vsync * (double)n_vsync;
                    }
                }
                prev_step_us = now_us;
                steps = (int)sim_acc;
                sim_acc -= (double)steps;
                if (steps > 4) {
                    steps = 4;
                    sim_acc = 0.0;
                }
                if (steps < 0)
                    steps = 0;
                alpha = sim_acc;
            }
        } else if (spd != 1.0 || guimo_hal_is_paced_window()) {
            /* Windowed / --speed / --smooth pacing: g_614c paces each frame to
             * exact (16000 / spd) us (or hardware VSync lock), so avoid double-
             * sleeping via 1ms-quantized g_65508(16 - elapsed) or spurious 2-step
             * catch-up on normal single-frame intervals, while scaling genuine lag
             * spikes cleanly by target_ms. Headless & --replay keep DOS timing. */
            double target_ms = 16.0 / spd;
            if ((double)elapsed <= target_ms * 1.5) {
                steps = 1;
                frac_acc = 0.0f;
            } else {
                double r = (double)elapsed / target_ms;
                steps = (int)r;
                frac_acc += r - g_68150(r);
                steps += (int)frac_acc;
                frac_acc = frac_acc - g_68150(frac_acc);
                if (steps > 4)
                    steps = 4;
                if (steps <= 0)
                    steps = 1;
            }
        } else if (elapsed <= 16) {
            if (16 - elapsed > 0)
                g_65508(16 - elapsed);
            steps = 1;
            frac_acc = 0.0f;
        } else {
            double r = (double)elapsed / (double)ms;
            steps = (int)r;
            frac_acc += r - g_68150(r);
            steps += (int)frac_acc;
            frac_acc = frac_acc - g_68150(frac_acc);
            if (steps > 4)
                steps = 4;
            if (steps <= 0)
                steps = 1;
        }
        guimo_hal_note_stage_step(steps, elapsed);
        g_65448();

        for (step_i = 0; step_i < steps; step_i++) {
            if (use_interp && step_i == steps - 1) {
                interp_snapshot_prev(w);
                interp_has_prev = 1;
            }
            g_49e30(w);
            if (w->f1f5e8->difficulty == 3 && w->f1f5c8 == 0 && info->level != 0) {
                if (w->f10 == 0) {
                    if (w->f167c == 0)
                        w->f10 = 1;
                } else if (w->f167c <= 5) {
                    if (w->f0c == 0x320) {
                        w->f0c = 0;
                        spawn_x = w->f1f58c->f04 >> 7;
                        spawn_y = w->f1f58c->f08 >> 7;
                        void *e = init_enemy_247f8(g_667c0(0xa28), w, w->f1f794, &w->f1f7a0, w->f1f798, w->f1f79c);
                        if (!((unsigned)RAND_12C() % 2))
                            g_49840(w, e, (unsigned short)spawn_x, (unsigned short)spawn_y, 3);
                        else
                            g_49840(w, e, (unsigned short)spawn_x, (unsigned short)spawn_y, 0);
                        g_4b4d0(w, e);
                    } else {
                        w->f0c++;
                    }
                } else {
                    w->f10 = 0;
                }
            }

            if (step_i != steps - 1) {
                g_48c20(w);
                g_8f2c(&w->f1f7a0);
                if (w->f1f5c8 == 0) {
                    g_4bed0(w, 0);
                    g_4a9f0(w, 0);
                }
                switch (info->level) {
                case 2: g_6bcc(&w->f1f7a0, 0); break;
                case 1: g_6dfc(&w->f1f7a0, 0); break;
                case 3: g_702c(&w->f1f7a0, 0); break;
                case 4: g_7a4c(&w->f1f7a0, 0); break;
                case 0:
                case 5: g_844c(&w->f1f7a0, 0); break;
                }
                g_4a440(w, 1);
            }
        }

        g_65448();
        if (steps > 0)
            g_48c20(w);

        int do_interp_render = (use_interp && interp_has_prev && alpha < 0.999) ? 1 : 0;
        int alpha_q12 = 4096;
        if (do_interp_render) {
            alpha_q12 = (int)(alpha * 4096.0 + 0.5);
            if (alpha_q12 < 0)
                alpha_q12 = 0;
            if (alpha_q12 > 4096)
                alpha_q12 = 4096;
            interp_apply_cam(w, alpha_q12, &saved_cam);
        }
        guimo_interp_draw_only = (use_interp && steps == 0) ? 1 : 0;

        {
            const char *surf = (const char *)&w->f1f7a0;
            int map_w = *(const unsigned short *)(surf + 0x628);
            int map_h = *(const unsigned short *)(surf + 0x62a);
            int cam_x = *(const short *)(surf + 0x668);
            int cam_y = *(const short *)(surf + 0x66a);
            guimo_hal_overscan_begin_frame(map_w, map_h, cam_x, cam_y);
            {
                unsigned char *ov_b = 0;
                int ov_w = 0, ov_h = 0, ov_x0 = 0, ov_y0 = 0;
                int has_ov = guimo_hal_overscan_get_target(&ov_b, &ov_w, &ov_h, &ov_x0, &ov_y0);
                if (guimo_hal_hires_font_available()) {
                    if (has_ov)
                        guimo_hal_hires_text_begin(ov_w, ov_h);
                    else
                        guimo_hal_hires_text_begin(320, 200);
                }
                if (guimo_hal_hires_tiles_active()) {
                    if (has_ov)
                        guimo_hal_hires_tiles_clear_frame(ov_w, ov_h, 0, 0, ov_w, ov_h);
                    else
                        guimo_hal_hires_tiles_clear_frame(320, 200, 0, 4, 320, 192);
                }
            }
        }
        switch (w->f1f5e8->detail) {
        case 2:
            g_6aac(&w->f1f7a0);
            switch (info->level) {
            case 2: g_6bcc(&w->f1f7a0, 1); break;
            case 1: g_6dfc(&w->f1f7a0, 1); break;
            case 3: g_702c(&w->f1f7a0, 1); break;
            case 4: g_7a4c(&w->f1f7a0, 1); break;
            case 0:
            case 5: g_844c(&w->f1f7a0, 1); break;
            }
            break;
        case 1:
            g_6aac(&w->f1f7a0);
            break;
        case 0:
            guimo_hal_hires_stage_bg_disable_frame();
            g_64ac(&w->f1f7a0);
            break;
        }
        if (steps > 0)
            g_8f2c(&w->f1f7a0);
        g_626c(&w->f1f7a0, 0);
        if (do_interp_render)
            interp_apply_actors(w, alpha_q12);
        g_4a440(w, 0);
        if (do_interp_render)
            interp_restore_actors();
        g_626c(&w->f1f7a0, 2);
        if (w->f1f630 != 0) {
            if (guimo_hal_hires_tiles_active()) {
                if (guimo_hal_overscan_active()) {
                    guimo_hal_hires_tiles_begin_hud_layer();
                    g_491d0(w);
                    guimo_hal_hires_tiles_end_hud_layer();
                } else {
                    static unsigned char s_vga_hud_buf[336 * 208];
                    char *surf = (char *)&w->f1f7a0;
                    unsigned char *orig_px = *(unsigned char **)(surf + 0x8);
                    int cam_x = *(short *)(surf + 0x668);
                    int cam_y = *(short *)(surf + 0x66a);
                    memset(s_vga_hud_buf, 0, sizeof(s_vga_hud_buf));
                    *(unsigned char **)(surf + 0x8) = s_vga_hud_buf;
                    g_491d0(w);
                    *(unsigned char **)(surf + 0x8) = orig_px;
                    guimo_hal_hires_tiles_capture_vga_hud(
                        s_vga_hud_buf + (cam_y & 15) * 336 + (cam_x & 15), 336);
                }
            } else {
                g_491d0(w);
            }
        }
        if (w->f1f5c8 == 0) {
            g_4bed0(w, 1);
            if (guimo_hal_overscan_active()) {
                char *surf = (char *)&w->f1f7a0;
                unsigned char *surf_px = *(unsigned char **)(surf + 0x8);
                int cam_x = *(short *)(surf + 0x668);
                int cam_y = *(short *)(surf + 0x66a);
                if (surf_px)
                    guimo_hal_clear_viewport_320x192(
                        surf_px + (cam_y & 15) * 336 + (cam_x & 15), 336);
                guimo_hal_overscan_set_suspend(1);
                g_4a9f0(w, 1);
                guimo_hal_overscan_set_suspend(0);
                if (*(int *)((char *)w + 0x1f654) > 0 && surf_px) {
                    guimo_hal_overscan_capture_minimap(
                        surf_px + (cam_y & 15) * 336 + (cam_x & 15), 336);
                }
            } else {
                g_4a9f0(w, 1);
            }
        }
        guimo_interp_draw_only = 0;

        if (w->f1f5c8 == 1) {
            g_4bca0(w, g_46aa6, -1, -1);
            info->status = 0;
            poll_joy(w->f1f798);
            if (g_85149 == 1) {
                interp_restore_cam(w, &saved_cam);
                g_4a8f0(w, info);
    if (guimo_hal_is_instant_clear() && info->status == 2)
        info->score += 1000;
                int r = g_4b160(w);
                if (r != 1)
                    return r;
                /* t_4b160 clears VRAM via g_4220 (and may run the high-score screen
                 * t_57c4c), which tears down hi-res stage BG & tiles; re-activate
                 * them from the already-cached stage assets before restarting. */
                hires_activate_stage(w, info->level);
                first_frame = 1;
                cheat_all_items = 0;
                boss_trigger = 0;
                boss_spawned = 0;
                w->f1f57c->obj->f58 = info->score = 0;
                goto restart_loop;
            }
            poll_joy(w->f1f798);
            if (g_85165 == 1)
                w->f1f5ec = 1;
        }

        poll_joy(w->f1f798);
        if (g_85135 == 1) {
            if (w->f1f5c8 == 0 && w->f1f630 != 0) {
                g_4bca0(w, g_46ab9, -1, -1);
                g_614c(&w->f1f7a0);
                do {
                    g_614c(&w->f1f7a0);
                    g_65508(16);
                    poll_joy(w->f1f798);
                    if (g_85149 == 1) {
                        info->status = 0;
                        w->f1f5ec = 1;
                        break;
                    }
                    poll_joy(w->f1f798);
                    if (g_85165 == 1)
                        break;
                } while (1);
                prev_step_us = 0;
            } else if (w->f1f630 == 0) {
                w->f1f5ec = 1;
            }
        } else if (w->f1f5d4 == 1) {
            w->f1f5d0 = g_654f8();
            if (w->f1f5d0 - w->f1f5cc > 1000) {
                g_4bca0(w, bufB, -1, -1);
                if (w->f1f5d0 - w->f1f5cc > 4000)
                    w->f1f5d4 = 0;
            }
        }

        g_614c(&w->f1f7a0);
        interp_restore_cam(w, &saved_cam);
        poll_joy(w->f1f798);
        if (g_8514d == 1 && w->f1f630 != 0 && w->f1f5c8 == 0) {
            int saved_t = g_65448();
            g_3a70(&w->f1f7a0);
            g_3b10(&w->f1f7a0);
            if (w->f1f5e8->sfx != 0)
                g_5dc70(w->f1f79c, w->f1f548[0], 0, 100);
            do {
                g_614c(&w->f1f7a0);
                g_65508(16);
                poll_joy(w->f1f798);
            } while (g_8514d == 1);
            g_9234(w->f1f798);
            for (i = 0; i < 4; i++)
                cheat_pos[i] = 0;
            do {
                g_614c(&w->f1f7a0);
                g_65508(16);
                if (g_687e4()) {
                    ch = g_85bf1[g_68784() & 0xff];
                    for (i = 0; i <= 3; i++) {
                        if (cheats[i][cheat_pos[i]] == ch) {
                            if ((cheat_pos[i] += 1) == (int)strlen(cheats[i])) {
                                cheat_pos[i] = 0;
                                if (w->f1f5e8->difficulty != 3) {
                                    switch (i) {
                                    case 0:
                                        if (cheat_all_items == 0) {
                                            cheat_all_items = 1;
                                            g_1c900(w->f1f58c->obj);
                                        }
                                        break;
                                    case 1:
                                        w->f1f580 = w->f1f57c;
                                        while (w->f1f580 != 0) {
                                            if (w->f1f580->obj->f20 == 3)
                                                w->f1f580->obj->f20 = 0;
                                            w->f1f580 = w->f1f580->next;
                                        }
                                        break;
                                    case 2:
                                        w->f1f57c->obj->f48 = -1;
                                        break;
                                    }
                                }
                            }
                        } else {
                            cheat_pos[i] = 0;
                        }
                    }
                } else if (g_8514d == 1) {
                    ch = 'P';
                } else if (g_85135 == 1) {
                    ch = 0x1b;
                } else {
                    ch = 0;
                }
            } while (ch != 'P' && ch != 0x1b);
            while (g_687e4())
                g_68784();
            g_91e4(w->f1f798);
            do {
                g_614c(&w->f1f7a0);
                g_65508(16);
                poll_joy(w->f1f798);
            } while (g_8514d == 1 || g_85135 == 1);
            g_3aa0(&w->f1f7a0);
            g_654a8(saved_t);
            prev_step_us = 0;
        }

        poll_joy(w->f1f798);
        if (g_8516f == 1) {
            if (f10_held == 0) {
                f10_held = 1;
                switch (w->f1f5e8->detail) {
                case 2:
                    w->f1f5e8->detail = 1;
                    g_4be20(w, g_46ac5);
                    break;
                case 1:
                    w->f1f5e8->detail = 0;
                    g_4be20(w, g_46ad5);
                    break;
                case 0:
                    w->f1f5e8->detail = 2;
                    g_4be20(w, g_46ae2);
                    break;
                }
            }
        } else {
            f10_held = 0;
        }

        if (w->f1f5c8 == 0 && boss_spawned == 0) {
            switch (info->level) {
            case 1:
                if (w->f161c == 0) {
                    if (w->f1f788 == 0) {
                        w->f1f5ec = 1;
                        info->status = 2;
                    } else {
                        boss_trigger = 1;
                    }
                }
                break;
            case 2:
                if (w->f15d8 == 0) {
                    if (w->f1f788 == 0) {
                        w->f1f5ec = 1;
                        info->status = 2;
                    } else {
                        boss_trigger = 1;
                    }
                }
                break;
            case 3:
                if (w->f16e4 == 0) {
                    if (w->f1f788 == 0) {
                        w->f1f5ec = 1;
                        info->status = 2;
                    } else {
                        boss_trigger = 1;
                    }
                }
                break;
            case 4:
                if (w->f170c == 0) {
                    if (w->f1f788 == 0) {
                        w->f1f5ec = 1;
                        info->status = 2;
                    } else {
                        boss_trigger = 1;
                    }
                }
                break;
            case 5:
                if (w->f1728 == 0) {
                    if (w->f1f788 == 0) {
                        w->f1f5ec = 1;
                        info->status = 2;
                    } else {
                        boss_trigger = 1;
                    }
                }
                break;
            }
        }

        if (boss_trigger == 1) {
            boss_trigger = 0;
            g_4be20(w, g_46af0);
            spawn_x = w->f1f58c->f04 >> 7;
            spawn_y = w->f1f58c->f08 >> 7;
            void *e = init_boss_27c38(g_667c0(0x2ac), w, w->f1f794, &w->f1f7a0, w->f1f798, w->f1f79c);
            if (!((unsigned)RAND_12C() % 2))
                g_49840(w, e, (unsigned short)spawn_x, (unsigned short)spawn_y, 3);
            else
                g_49840(w, e, (unsigned short)spawn_x, (unsigned short)spawn_y, 0);
            boss_spawned = 1;
        }

        if (boss_spawned == 1 && w->f173c == 0) {
            w->f1f5ec = 1;
            info->status = 2;
        }

        if (guimo_hal_is_instant_clear() && w->f1f630 != 0 && w->f1f5b0 >= 3) {
            w->f1f5ec = 1;
            info->status = 2;
        }

        w->f1f5b0++;
        if (first_frame == 1) {
            g_4630(&w->f1f7a0, 1);
            int t = g_654f8();
            w->f1f5b8 = t;
            w->f1f5b4 = t;
            w->f1f5cc = t;
            prev_step_us = 0;
            first_frame = 0;
        }
    } while (w->f1f5ec == 0);

    if (info->status == 2) {
        g_4bca0(w, g_46afb, -1, -1);
        g_614c(&w->f1f7a0);
        if (w->f1f5e8->sfx != 0) {
            g_5dc70(w->f1f79c, w->f1f548[1], -30, 100);
            g_5dc70(w->f1f79c, w->f1f548[1], 30, 100);
        }
        g_5dab0(w->f1f79c);
        g_65508(guimo_hal_is_instant_clear() ? 300 : 5000);
    }

    g_4a8f0(w, info);
    if (guimo_hal_is_instant_clear() && info->status == 2)
        info->score += 1000;
    w->f1f5b8 = g_654f8();
    w->f1f5bc = w->f1f5b8 - w->f1f5b4;
    if (w->f1f5bc == 0)
        w->f1f5c0 = 0.0f;
    else
        w->f1f5c0 = (float)w->f1f5b0 / (g_46b0c * (float)w->f1f5bc);

    g_5da90(w->f1f79c);
    g_4550(&w->f1f7a0, 1);
    guimo_hal_hires_end_screen();
    g_4220(&w->f1f7a0);
    return 1;
}
