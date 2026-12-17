#ifndef GUIMO_MAP_H
#define GUIMO_MAP_H

#include "guimo_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* One sub-tile or sprite bitmap */
typedef struct GuimoSpriteFrame {
    uint16_t stride;
    uint16_t height;
    uint8_t  pixels[1];
} GuimoSpriteFrame;

/* Per-frame bounding-box / origin metadata */
typedef struct GuimoFrameMeta {
    uint8_t pad_right;  /* original f1f4 / f0 */
    uint8_t xoff;       /* original f1f5 */
    uint8_t yoff;       /* original f1f6 */
    uint8_t pad_bottom; /* original f1f7 / f3 */
} GuimoFrameMeta;

/* .SPS animation sequence descriptor */
typedef struct GuimoSpsAnim {
    int32_t start;
    int32_t end;
    int32_t mode;
} GuimoSpsAnim;

/* Animation frame set / sprite bank */
typedef struct GuimoFrameSet {
    GuimoSpriteFrame *frames[125];
    GuimoFrameMeta    meta[125];
    int32_t           count;
    int32_t           flag;
    uint8_t           width;
    uint8_t           height;
    GuimoSpsAnim      anim[10];
    uint8_t           delay[100];
} GuimoFrameSet;

/* On-disk .MAA tile animation record (72 B = 0x48 B) */
typedef struct GuimoMaaEntry {
    uint16_t tiles[32];
    int32_t  count;        /* +0x40: number of animation frames (0 = end) */
    int32_t  param;        /* +0x44: delay / tick parameter */
} GuimoMaaEntry;

/* Canonical unified map / tile grid + viewport + palette + parallax descriptor.
 * Leading fields up through `height` MUST match GuimoViewport (guimo_types.h)
 * and GuimoG5 exactly. Legacy per-TU shadow structs (GuimoG2, GuimoG5Viewport,
 * GuimoPalViewport, GuimoDacViewport) unify directly onto GuimoViewport / GuimoMap. */
typedef struct GuimoMap {
    uint8_t       *pixels;        /* +0x000: 0x11b80 B tile-aligned backbuffer */
    int32_t        pitch;         /* +0x008: 336 (0x150) */
    uint8_t        pal[768];      /* +0x00c: active 8-bit RGB palette */
    uint8_t        pal2[768];     /* +0x30c: backup 8-bit RGB palette */
    void          *handle;        /* +0x610: FIO archive handle */
    int32_t        mode;          /* +0x618: display / vsync mode */
    void          *tct_buf;       /* +0x620: 64 KiB .TCT translucency LUT */
    int32_t        src_x;         /* +0x628 */
    int32_t        src_stride;    /* +0x62c */
    int16_t        clip_x0;       /* +0x630: camera viewport left (px) */
    int16_t        clip_y0;       /* +0x632: camera viewport top (px) */
    int16_t        clip_x1;       /* +0x634: camera viewport right (px) */
    int16_t        clip_y1;       /* +0x636: camera viewport bottom (px) */
    uint16_t       width;         /* +0x638: map width in 16x16 tiles */
    uint16_t       height;        /* +0x63a: map height in 16x16 tiles */

    int32_t        cam_x_fp;      /* 1/128-px fixed-point camera x */
    int32_t        cam_y_fp;      /* 1/128-px fixed-point camera y */
    uint8_t        rgb_area[0x3000]; /* .RGB palette file buffer (g5_5eac / t_5efc) */

    uint16_t      *tiles;         /* .MAP tile grid */
    uint16_t      *alt_tiles;     /* .MAO overlay tile grid */
    uint8_t       *sub_ptr[15];   /* .BK0..9 packed 16x16 tile banks */
    int32_t        num_banks;
    uint8_t        sub_idx[0x960];
    int32_t        tile_off[0x960];
    uint8_t        flags[0x960];  /* .AT tile attribute flags */

    GuimoMaaEntry  maa[216];      /* .MAA tile animation records */
    int16_t        maa_state[216];
    int32_t        maa_param[216];
    int32_t        num_maa;

    uint8_t       *wal_pixels;    /* .WAL parallax background */
    uint16_t       wal_width;
    uint16_t       wal_height;

    void          *meteor_frames[64];
    int32_t        meteor_count;
    int32_t        meteor_index[4];
    void          *bat_frames[64];
    int32_t        bat_count;
    int32_t        bat_index[3];
    void          *phantom_frames[64];
    int32_t        phantom_count;
    int32_t        phantom_index[2];
    void          *leaf_frames[64];
    int32_t        leaf_count;
    int32_t        leaf_index[4];
    void          *satel_frames[64];
    int32_t        satel_count;
    int32_t        satel_index[2];

    int32_t        amb_x1[4], amb_y1[4], amb_z1[4];
    int32_t        amb_f7be0, amb_f7be4, amb_f7be8, amb_f7c1c;
    int32_t        amb_x2[4], amb_y2[4], amb_z2[4], amb_f7cbc;
    int32_t        amb_x3[3], amb_d3a[3], amb_y3[3], amb_d3b[3], amb_z3[3], amb_f7d04;
    int32_t        amb_x4[2], amb_d4a[2], amb_y4[2], amb_d4b[2], amb_z4[2], amb_f7d44;
    int32_t        amb_x5[2], amb_d5a[2], amb_y5[2], amb_d5b[2], amb_z5[2];

    int32_t        minimap_loaded;
    void          *minimap_data;
} GuimoMap;

#ifdef __cplusplus
}
#endif

#endif /* GUIMO_MAP_H */
