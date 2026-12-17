#ifndef GUIMO_LEVEL_H
#define GUIMO_LEVEL_H

#include "guimo_types.h"
#include "guimo_map.h"
#include "guimo_world.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GuimoLevelConfig {
    int32_t detail;
    int32_t f04;
    int32_t music;
    int32_t sfx;
    int32_t f10;
    int32_t difficulty;
} GuimoLevelConfig;

typedef struct GuimoGameInfo {
    int32_t level;
    int32_t status;
    int32_t score;
    int32_t f0c;
    int32_t f10;
    int32_t f14;
} GuimoGameInfo;

typedef struct GuimoLevelNode {
    GuimoListNode base;
    int32_t       x1;
    int32_t       y1;
    int32_t       x2;
    int32_t       y2;
} GuimoLevelNode;

typedef struct GuimoLevelSpriteBank {
    GuimoSpriteFrame *spr[256];
    int32_t           count;
    uint8_t           max_w;
    uint8_t           max_h;
} GuimoLevelSpriteBank;

/* Unified surface block: canonical GuimoMap (which shares prefix with GuimoViewport/GuimoG5). */
typedef union GuimoLevelSurface {
    GuimoMap      map;
    GuimoViewport vp;
} GuimoLevelSurface;

/* Canonical unified 64-bit level world shared across t_420e0, t_42660,
 * t_46490, t_46720, t_46890, t_46b10, t_4b040, t_4b160, t_53fcc, and t_558fc.
 */
typedef struct GuimoLevelWorld {
    GuimoWorld           base;            /* MUST be at offset 0 */
    int32_t              f0c;
    int32_t              f10;
    char                 ent_names[106][0x30];
    int32_t              loaded[106];
    int32_t              type_counts[106];
    int32_t              f31c4;           /* next WAV sample slot */
    void                *tab_a[106][100];
    GuimoLevelSpriteBank banks[6];
    int32_t              f1f548[5];       /* shared WAV sample IDs */
    int32_t              pow10[8];
    GuimoLevelNode      *f1f57c;          /* actor/entity list head */
    GuimoLevelNode      *f1f580;          /* actor/entity list cur */
    GuimoLevelNode      *f1f584;          /* actor/entity list tail */
    int32_t              f1f588;
    GuimoLevelNode      *f1f58c;          /* display/bbox list head */
    GuimoLevelNode      *f1f590;          /* display/bbox list cur */
    GuimoLevelNode      *f1f594;          /* display/bbox list tail */
    GuimoLevelNode      *f1f598;
    GuimoLevelNode      *f1f59c;
    GuimoLevelNode      *f1f5a0;
    int32_t              f1f5a4;
    GuimoLevelNode      *f1f5a8;
    GuimoLevelNode      *f1f5ac;
    int32_t              f1f5b0;
    int32_t              f1f5b4;
    int32_t              f1f5b8;
    int32_t              f1f5bc;
    float                f1f5c0;
    int32_t              f1f5c4;
    int32_t              f1f5c8;
    int32_t              f1f5cc;
    int32_t              f1f5d0;
    int32_t              f1f5d4;
    int32_t              f1f5e0;
    int32_t              f1f5e4;
    GuimoLevelConfig    *f1f5e8;          /* settings pointer */
    int32_t              f1f5ec;          /* quit/event flag */
    int32_t              f1f5f0;          /* skip_preload */
    int32_t              f1f5f4;
    int32_t              f1f5f8;
    int32_t              f1f5fc;
    char                 level_name[48];
    int32_t              f1f630;          /* level index / has_config */
    int32_t              f1f634;
    int32_t              f1f638;
    int32_t              f1f63c;
    int32_t              f1f640;
    int32_t              f1f644;          /* HUD cached cur_hp */
    int32_t              f1f648;          /* HUD cached max_hp */
    int32_t              f1f64c;
    int32_t              f1f650;          /* HUD cached score / game-over score */
    int32_t              f1f654;          /* minimap slide y */
    int32_t              f1f658;          /* minimap blink counter */
    int32_t              f1f65c;          /* minimap icon frame */
    int32_t              f1f660;
    int32_t              f1f664;
    int32_t              f1f668;
    int32_t              f1f66c;
    int32_t              f1f670;
    int32_t              f1f674;
    char                 f1f678[0x100];
    int32_t              f1f778;
    int32_t              f1f77c;
    int32_t              f1f780;
    int32_t              f1f784;
    int32_t              f1f788;          /* boss_mode / final_stage */
    int32_t              f1f78c;
    void                *f1f790;          /* gfx */
    void                *f1f794;          /* dat (FIO archive) */
    int32_t             *f1f798;          /* joy (&ctx->joy_enabled) */
    void                *f1f79c;          /* snd (GuimoSoundMgr *) */
    GuimoLevelSurface    surface;
    void                *f2781c;          /* session (GuimoSession *) */
} GuimoLevelWorld;

#ifdef __cplusplus
}
#endif

#endif /* GUIMO_LEVEL_H */
