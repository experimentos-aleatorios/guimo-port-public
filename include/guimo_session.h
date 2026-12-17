#ifndef GUIMO_SESSION_H
#define GUIMO_SESSION_H

#include "guimo_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GuimoSessionRgb {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} GuimoSessionRgb;

typedef struct GuimoSessionHighScore {
    char    name[12];
    int32_t score;
} GuimoSessionHighScore;

/* 0x98-byte persistent settings block (GUIMO.SET) */
typedef struct GuimoSessionSettings {
    int32_t               detail;           /* original +0x7ac8 (f7ac8) */
    int32_t               sample_rate;      /* original +0x7acc (f04)   */
    int32_t               sfx_vol;          /* original +0x7ad0         */
    int32_t               mus_vol;          /* original +0x7ad4         */
    int32_t               f7ad8;            /* original +0x7ad8 (f10)   */
    int32_t               difficulty;       /* original +0x7adc (f7adc) */
    int32_t               f7ae0;            /* original +0x7ae0         */
    GuimoSessionHighScore scores[6];        /* 6 * 16 = 96 bytes        */
    int32_t               saved_score;      /* original +0x7b44         */
    int32_t               saved_cleared[5]; /* original +0x7b48..7b58   */
    int32_t               saved_sel;        /* original +0x7b5c         */
} GuimoSessionSettings;

/* Canonical unified 64-bit game session shared across t_53fcc, t_5310c,
 * t_534ac, t_558fc, t_51fcc, t_522bc, t_516fc, t_5397c, t_5a7bc, t_58f3c,
 * t_5b08c, and t_525dc.
 */
typedef struct GuimoSession {
    int32_t              header_flags;      /* original +0x0000 */
    int32_t              header_pad;        /* 8-byte align embedded gfx/dat/snd */
    uint8_t              gfx[0x800];        /* embedded graphics/viewport store (>= sizeof(GuimoG2)) */
    uint8_t              dat[0x4900];       /* embedded GuimoFioArchive (>= 0x4870) */
    int32_t              joy_enabled;       /* keyboard/joystick status */
    int32_t              joy_pad;           /* 8-byte align snd */
    uint8_t              snd[0x3000];       /* embedded sound/audio manager store (>= 0x2c38) */

    /* Loaded 64-bit sprite & font handles */
    void                *font_jack[256];
    void                *spr_disk;
    void                *spr_mainmenu;
    void                *spr_menuopt[4];
    void                *spr_spin[11];
    void                *spr_guimotit;
    void                *spr_jacklogo;
    void                *spr_watplasm[11];
    void                *spr_intro00;
    void                *spr_intro01[16];

    /* 256-color RGB palettes (768 bytes each) */
    uint8_t              pal_intro00[768];
    uint8_t              pal_jacklogo[768];
    uint8_t              pal_guimotit[768];
    uint8_t              pal_guimo[768];
    uint8_t              pal_mainmenu[768];
    uint8_t              pal_disk[768];
    uint8_t              pal_wat[4][768];

    /* Runtime menu, settings, and map state */
    int32_t              f7ac4;             /* video_mode / nosound flag */
    GuimoSessionSettings settings;
    int32_t              f7b60;
    int32_t              f7b68;
    int32_t              flame_y;
    float                f7b7c;
    char                 map_names[5][0x30];
    int32_t              has_map[6];
    int32_t              is_full;
} GuimoSession;

#ifdef __cplusplus
}
#endif

#endif /* GUIMO_SESSION_H */
