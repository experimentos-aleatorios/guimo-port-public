#ifndef GUIMO_SOUND_H
#define GUIMO_SOUND_H

#include "guimo_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Canonical 64-bit sound manager object embedded inside GuimoSession::snd.
 * Replaces the mismatched per-TU shadow structs across t_5d830..t_5de50. */
typedef struct GuimoSoundMgr {
    void    *fio_handle;   /* +0x00: FIO archive handle (was int at +0x00) */
    int32_t  sample_rate;  /* +0x08: e.g. 0xac44 (was +0x0c) */
    int32_t  active;       /* +0x0c: 1 when audio initialized (was +0x08) */
    int32_t  sfx_vol;      /* +0x10: 0..100 (was +0x10) */
    int32_t  mus_vol;      /* +0x14: 0..100 (was +0x14) */
    void    *mod_handle;   /* +0x18: loaded .MOD song handle */
    void    *ch[512];      /* +0x20: 512 loaded .WAV sample handles */
} GuimoSoundMgr;

#ifdef __cplusplus
}
#endif

#endif /* GUIMO_SOUND_H */
