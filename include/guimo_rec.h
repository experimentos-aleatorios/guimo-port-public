#ifndef GUIMO_REC_H
#define GUIMO_REC_H

#include "guimo_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Deterministic frame-by-frame recording & replay (input + timer + full RNG). */
bool guimo_rec_start_record(const char *path, uint32_t rng_seed);
bool guimo_rec_start_replay(const char *path, bool realtime);
void guimo_rec_stop(void);

/* Async-signal-safe flush called from crash handlers (SIGSEGV/SIGABRT/SIGFPE)
 * so recordings remain intact right up to the exact crash event. */
void guimo_rec_flush_crash(void);

bool guimo_rec_is_recording(void);
bool guimo_rec_is_replaying(void);
bool guimo_rec_is_realtime(void);

/* Timer hook: records or replays exact guimo_hal_ticks_ms() return value. */
uint64_t guimo_rec_ticks_ms(uint64_t live_ticks_ms);

/* Poll/input hooks called from guimo_hal_poll_events(). */
void guimo_rec_poll_begin(void);
void guimo_rec_record_key(uint8_t scancode, uint8_t down);
void guimo_rec_record_quit(void);

/* Replays any key/quit events stamped at the current poll sequence.
 * Returns true if the recording ended with EV_QUIT on this poll. */
bool guimo_rec_replay_poll(uint8_t *keys_std, uint8_t *keys_ext, uint8_t *last_sc_out);

/* Frame hook called on every present (full/view/fade).
 * In record mode: logs (frame_num, crc32, rng_cursor, ticks_ms).
 * In replay mode: verifies crc32 and rng_cursor against recorded values.
 * Returns true if replay has reached the end of the recording and should stop. */
bool guimo_rec_on_frame(uint32_t frame_num, uint32_t vram_crc32);

/* Replay verification counters (for unit tests & CLI summary). */
void guimo_rec_get_stats(uint32_t *frames_checked, uint32_t *crc_mismatches,
                         uint32_t *rng_mismatches);

#ifdef __cplusplus
}
#endif

#endif /* GUIMO_REC_H */
