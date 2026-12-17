/* m32 override for src/g64/g64.c
 * Replaces the 7 COFF .byte transcription blocks with clean 32-bit ILP32 C
 * implementations from ../guimo-decomp-5th/probes/g64_{42a0,4a60,626c,641c,65728,65820,659d0}/READABLE.c
 * preserving exact 32-bit offsets and semantics.
 */
#include <pc.h>
#include <string.h>

void g64_pad0(void)
{
}

typedef struct {
    char pad0[8];
    unsigned char *buf;       /* +0x008: 320x200 framebuffer base */
    char pad1[0x610 - 0xc];
    unsigned char *remap_tbl; /* +0x610: 256x256 palette-remap lookup table */
} Screen42a0;

void t_042a0(Screen42a0 *p, unsigned char *spr, int x, int y, int dir, int remap)
{
    unsigned short skip;
    unsigned short w;
    unsigned char h;
    int x2;
    int y2;
    unsigned char *dst;
    unsigned char *src;
    unsigned char *tbl;
    int row;
    int col;

    skip = 0;
    w = *(unsigned short *)spr;
    h = spr[2];

    x2 = x + (int)w - 1;
    y2 = y + (int)h - 1;
    if (x2 < 0 || x > 319 || y2 < 0 || y > 199)
        return;

    if (y < 0) {
        y = -y;
        spr += y * (int)w;
        h -= (unsigned char)y;
        y = 0;
    } else if (y <= 199 && y2 > 199) {
        h -= (unsigned char)(y2 - 199);
    }

    if (x < 0 && x2 >= 0) {
        skip = (unsigned short)(-x);
        w -= skip;
        x = 0;
        if (dir == 0)
            spr += skip;
    } else if (x <= 319 && x2 > 319) {
        skip = (unsigned short)(x2 - 319);
        w -= skip;
        if (dir == 1)
            spr += skip;
    }

    dst = p->buf + x + y * 320;
    src = spr + 4;

    if (remap != 1) {
        switch (dir) {
        case 0:
            for (row = h; row != 0; row--) {
                for (col = w; col != 0; col--) {
                    unsigned char px = *src++;
                    if (px != 0)
                        *dst = px;
                    dst++;
                }
                dst += 320 - w;
                src += skip;
            }
            break;
        case 1:
            for (row = h; row != 0; row--) {
                for (col = w; col != 0; col--) {
                    unsigned char px = *src++;
                    if (px != 0)
                        dst[col - 1] = px;
                }
                dst += 320;
                src += skip;
            }
            break;
        }
    } else {
        tbl = p->remap_tbl;
        switch (dir) {
        case 0:
            for (row = h; row != 0; row--) {
                for (col = w; col != 0; col--) {
                    unsigned char px = *src++;
                    if (px != 0)
                        *dst = tbl[((unsigned int)(*dst) << 8) | px];
                    dst++;
                }
                dst += 320 - w;
                src += skip;
            }
            break;
        case 1:
            for (row = h; row != 0; row--) {
                for (col = w; col != 0; col--) {
                    unsigned char px = *src++;
                    if (px != 0) {
                        unsigned char *d = dst + col - 1;
                        *d = tbl[((unsigned int)(*d) << 8) | px];
                    }
                }
                dst += 320;
                src += skip;
            }
            break;
        }
    }
}

typedef struct {
    void *fh;                       /* +0x000 */
    char pad004[4];                 /* +0x004 */
    unsigned char *surf;            /* +0x008 */
    char pad00c[0x614 - 0x00c];     /* +0x00c */
    unsigned char *wal_buf;         /* +0x614 */
    int wal_w;                      /* +0x618 */
    int wal_h;                      /* +0x61c */
} G64Wal;

void t_4a60(G64Wal *p, int x, int y)
{
    unsigned char *dst = p->surf + 0x500;
    unsigned char *src = p->wal_buf + x + y * p->wal_w;
    int stride = p->wal_w;
    int row;

    for (row = 192; row > 0; row--) {
        memcpy(dst, src, 320);
        dst += 320;
        src += stride;
    }
}

typedef struct {
    void *fh;
    char pad0004[4];
    unsigned char *buf;             /* +0x008: 336-byte-stride offscreen buffer */
    char pad000c[0x624 - 0x00c];
    unsigned short *map;            /* +0x624 */
    unsigned short map_w;           /* +0x628 */
    unsigned short map_h;           /* +0x62a */
    char pad062c[0x634 - 0x62c];
    unsigned char *bank[10];        /* +0x634 */
    char pad065c[0x668 - 0x65c];
    short cam_x;                    /* +0x668 */
    short cam_y;                    /* +0x66a */
    char pad066c[0x670 - 0x66c];
    unsigned char tile_bank[2400];  /* +0x670 */
    int tile_off[2400];             /* +0xfd0 */
    unsigned char at[2400];         /* +0x3550 */
} Level626c;

extern int guimo_hal_overscan_get_target(unsigned char **out_buf, int *out_w, int *out_h,
                                         int *out_x0, int *out_y0);
extern _Bool guimo_hal_hires_tiles_active(void);
extern void guimo_hal_hires_tiles_push_slot(int layer, int bank, int slot, int sx, int sy, int wx, int wy);

void t_0626c(Level626c *p, int skip_flag)
{
    int hr_tiles = guimo_hal_hires_tiles_active() ? 1 : 0;
    int hr_layer = (skip_flag == 0) ? 0 : 1;
    unsigned char *ov_buf = 0;
    int ov_w = 0, ov_h = 0, ov_x0 = 0, ov_y0 = 0;
    if (guimo_hal_overscan_get_target(&ov_buf, &ov_w, &ov_h, &ov_x0, &ov_y0)) {
        /* Per-tile opacity cache: 0=unknown, 1=fully opaque, 2=has alpha, 3=all zero */
        static unsigned char s_tile_cls[2400];
        static int s_tile_off[2400];
        static unsigned char *s_bank0 = 0;
        if (p->bank[0] != s_bank0) {
            memset(s_tile_cls, 0, sizeof(s_tile_cls));
            s_bank0 = p->bank[0];
        }

        int itx0 = ov_x0 >> 4;
        int ity0 = ov_y0 >> 4;
        int itx1 = (ov_x0 + ov_w - 1) >> 4;
        int ity1 = (ov_y0 + ov_h - 1) >> 4;
        if (itx0 < 0) itx0 = 0;
        if (ity0 < 0) ity0 = 0;
        if (itx1 >= (int)p->map_w) itx1 = (int)p->map_w - 1;
        if (ity1 >= (int)p->map_h) ity1 = (int)p->map_h - 1;

        for (int ity = ity0; ity <= ity1; ity++) {
            int sy0 = ity * 16 - ov_y0;
            int r0 = (sy0 < 0) ? -sy0 : 0;
            int r1 = (sy0 + 16 > ov_h) ? (ov_h - sy0) : 16;
            const unsigned short *mrow = p->map + p->map_w * ity;
            for (int itx = itx0; itx <= itx1; itx++) {
                unsigned short tile = mrow[itx];
                if (tile == 0 || (p->at[tile] & 2) == skip_flag)
                    continue;
                const unsigned char *tsrc = p->bank[p->tile_bank[tile]] + p->tile_off[tile];
                unsigned char cls = 2;
                if (tile < 2400) {
                    if (s_tile_cls[tile] == 0 || s_tile_off[tile] != p->tile_off[tile]) {
                        int any_nz = 0, any_z = 0;
                        for (int k = 0; k < 256; k += 4) {
                            unsigned int v;
                            memcpy(&v, tsrc + k, 4);
                            if (v != 0) any_nz = 1;
                            if (((v - 0x01010101u) & ~v & 0x80808080u) != 0) any_z = 1;
                        }
                        cls = !any_nz ? 3 : (any_z ? 2 : 1);
                        s_tile_cls[tile] = cls;
                        s_tile_off[tile] = p->tile_off[tile];
                    } else {
                        cls = s_tile_cls[tile];
                    }
                }
                if (cls == 3)
                    continue;

                int sx0 = itx * 16 - ov_x0;
                if (hr_tiles) {
                    guimo_hal_hires_tiles_push_slot(hr_layer, (int)p->tile_bank[tile],
                                                    p->tile_off[tile] >> 8, sx0, sy0, itx, ity);
                    continue;
                }
                int c0 = (sx0 < 0) ? -sx0 : 0;
                int c1 = (sx0 + 16 > ov_w) ? (ov_w - sx0) : 16;
                if (cls == 1) {
                    unsigned int span = (unsigned int)(c1 - c0);
                    unsigned char *dr = ov_buf + (sy0 + r0) * ov_w + (sx0 + c0);
                    const unsigned char *sr = tsrc + r0 * 16 + c0;
                    for (int r = r0; r < r1; r++) {
                        memcpy(dr, sr, span);
                        dr += ov_w;
                        sr += 16;
                    }
                } else if (c0 == 0 && c1 == 16) {
                    unsigned char *dr = ov_buf + (sy0 + r0) * ov_w + sx0;
                    const unsigned char *sr = tsrc + r0 * 16;
                    for (int r = r0; r < r1; r++) {
                        for (int g = 0; g < 16; g += 4) {
                            unsigned int v;
                            memcpy(&v, sr + g, 4);
                            if (v == 0)
                                continue;
                            if (((v - 0x01010101u) & ~v & 0x80808080u) == 0) {
                                memcpy(dr + g, &v, 4);
                            } else {
                                if (sr[g + 0]) dr[g + 0] = sr[g + 0];
                                if (sr[g + 1]) dr[g + 1] = sr[g + 1];
                                if (sr[g + 2]) dr[g + 2] = sr[g + 2];
                                if (sr[g + 3]) dr[g + 3] = sr[g + 3];
                            }
                        }
                        dr += ov_w;
                        sr += 16;
                    }
                } else {
                    for (int r = r0; r < r1; r++) {
                        const unsigned char *sr = tsrc + r * 16 + c0;
                        unsigned char *dr = ov_buf + (sy0 + r) * ov_w + (sx0 + c0);
                        for (int c = c0; c < c1; c++) {
                            unsigned char px = *sr++;
                            if (px != 0)
                                *dr = px;
                            dr++;
                        }
                    }
                }
            }
        }
        return;
    }

    unsigned short tx, ty;
    unsigned short x0, x1, y0, y1;
    unsigned char *src;
    unsigned char *dst;
    int row_step;
    int row, col;

    dst = p->buf;
    row_step = 0x13b0;
    x0 = (unsigned short)(p->cam_x >> 4);
    y0 = (unsigned short)(p->cam_y >> 4);
    x1 = (unsigned short)(x0 + 20);
    y1 = (unsigned short)(y0 + 12);

    if (x1 >= p->map_w) {
        x1 = (unsigned short)(p->map_w - 1);
        row_step = 0x13c0;
    }
    if (y1 >= p->map_h) {
        y1 = (unsigned short)(p->map_h - 1);
    }

    for (ty = y0; ty <= y1; ty++) {
        for (tx = x0; tx <= x1; tx++) {
            unsigned short tile = p->map[p->map_w * ty + tx];
            if ((p->at[tile] & 2) != skip_flag && tile != 0) {
                if (hr_tiles) {
                    int sx = (int)tx * 16 - (int)p->cam_x;
                    int sy = (int)ty * 16 - (int)p->cam_y + 4;
                    guimo_hal_hires_tiles_push_slot(hr_layer, (int)p->tile_bank[tile],
                                                    p->tile_off[tile] >> 8, sx, sy, (int)tx, (int)ty);
                    dst += 16;
                    continue;
                }
                unsigned char *d = dst;
                src = p->bank[p->tile_bank[tile]] + p->tile_off[tile];
                for (row = 0; row < 16; row++) {
                    for (col = 0; col < 16; col++) {
                        unsigned char px = *src++;
                        if (px != 0)
                            *d = px;
                        d++;
                    }
                    d += 320;
                }
            }
            dst += 16;
        }
        dst += row_step;
    }
}

typedef struct {
    char pad0000[0x0008];
    unsigned char *buf;             /* +0x008: 336-byte-stride offscreen buffer */
    char pad000c[0x0668 - 0x000c];
    short cam_x;                    /* +0x668 */
    short cam_y;                    /* +0x66a */
} S641c;

void t_0641c(S641c *p)
{
    unsigned char *dst = p->buf + (p->cam_x % 16) + (p->cam_y % 16) * 336;
    unsigned char color = 0x90;
    int band_lines = 12;
    int y, x;

    for (y = 0; y < 192; y++) {
        for (x = 0; x < 320; x++) {
            dst[x] = color;
        }
        band_lines--;
        if (band_lines == 0) {
            color++;
            band_lines = 12;
        }
        dst += 336;
    }
}

struct timer_slot {
    int a;
    int active;
    int c;
};

extern struct timer_slot g_859ec[8];
extern int g_859e0;
extern int g_85a4c, g_85a50, g_85a54, g_85a58;
extern int g_85a5c, g_85a60, g_85a64, g_85a68;
extern int g_85a6c, g_85a70;
extern int g_85a74, g_85a78, g_85a7c, g_85a80;
extern int g_85a94, g_85a98;
extern int g_85a9c, g_85aa0, g_85aa4, g_85aa8;
extern void g_656d8(int handle, int rate);

int t_65728(int id)
{
    if (id < 0 || id > 7)
        return -1;
    if (g_859ec[id].active < 0)
        return -1;
    g_859ec[id].active = -1;
    g_859e0--;
    return -1;
}

void t_65780(void)
{
    unsigned char v;
    if (!g_85a4c)
        return;
    g_85a6c = 0;
    g_85a70 = 0;
    outportb(0x201, 0);
    v = inportb(0x201);
    if ((v & 0x10) == 0)
        g_85a6c = 1;
    if ((v & 0x20) == 0)
        g_85a70 = 1;
}

void t_657c0(void)
{
}

void t_657d0(void)
{
    unsigned char v;
    if (!g_85a5c)
        return;
    g_85a94 = 0;
    g_85a98 = 0;
    outportb(0x201, 0);
    v = inportb(0x201);
    if ((v & 0x40) == 0)
        g_85a94 = 1;
    if ((v & 0x80) == 0)
        g_85a98 = 1;
}

void t_65810(void)
{
}

static void poll_joy1(int limit)
{
    int count = 0;
    unsigned char st;

    outportb(0x201, 0);
    for (;;) {
        if (count == limit) {
            g_85a74 = 0x3000;
            return;
        }
        count++;
        st = inportb(0x201);
        if ((st & 1) == 0) {
            g_85a74 = count;
            for (;;) {
                if (count == limit) {
                    g_85a74 = 0x3000;
                    return;
                }
                count++;
                if ((inportb(0x201) & 2) == 0) {
                    g_85a78 = count;
                    return;
                }
            }
        }
        if ((st & 2) == 0) {
            g_85a78 = count;
            for (;;) {
                if (count == limit) {
                    g_85a74 = 0x3000;
                    return;
                }
                count++;
                if ((inportb(0x201) & 1) == 0) {
                    g_85a74 = count;
                    return;
                }
            }
        }
    }
}

void t_65820(void)
{
    if (!g_85a4c)
        poll_joy1(0xbff);
    else
        poll_joy1(0x3000);

    if (g_85a74 == 0x3000) {
        g_85a74 = g_85a7c;
        g_85a78 = g_85a80;
        g_85a50++;
        if (g_85a50 > 2) {
            g_85a4c = 0;
            g_656d8(g_85a54, 2000);
            g_656d8(g_85a58, 2000);
        }
    } else {
        if (!g_85a4c) {
            g_85a4c = 1;
            g_85a7c = g_85a74;
            g_85a80 = g_85a78;
            g_656d8(g_85a54, 100);
            g_656d8(g_85a58, 125);
        }
        g_85a50 = 0;
    }
}

void t_659c0(void)
{
}

static void poll_joy2_probe(int limit)
{
    int count = 0;
    unsigned char st;

    outportb(0x201, 0);
    for (;;) {
        if (count == limit) {
            g_85a9c = 0x3000;
            return;
        }
        count++;
        st = inportb(0x201);
        if ((st & 1) == 0) {
            g_85a9c = count;
            for (;;) {
                if (count == limit) {
                    g_85a9c = 0x3000;
                    return;
                }
                count++;
                if ((inportb(0x201) & 2) == 0) {
                    g_85aa0 = count;
                    return;
                }
            }
        }
        if ((st & 2) == 0) {
            g_85aa0 = count;
            for (;;) {
                if (count == limit) {
                    g_85a9c = 0x3000;
                    return;
                }
                count++;
                if ((inportb(0x201) & 1) == 0) {
                    g_85a9c = count;
                    return;
                }
            }
        }
    }
}

static void poll_joy2_active(int limit)
{
    int count = 0;
    unsigned char st;

    outportb(0x201, 0);
    for (;;) {
        if (count == limit) {
            g_85a9c = 0x3000;
            return;
        }
        count++;
        st = inportb(0x201);
        if ((st & 4) == 0) {
            g_85a9c = count;
            for (;;) {
                if (count == limit) {
                    g_85a9c = 0x3000;
                    return;
                }
                count++;
                if ((inportb(0x201) & 4) == 0) {
                    g_85aa0 = count;
                    return;
                }
            }
        }
        if ((st & 8) == 0) {
            g_85aa0 = count;
            for (;;) {
                if (count == limit) {
                    g_85a9c = 0x3000;
                    return;
                }
                count++;
                if ((inportb(0x201) & 8) == 0) {
                    g_85a9c = count;
                    return;
                }
            }
        }
    }
}

void t_659d0(void)
{
    if (!g_85a5c)
        poll_joy2_probe(0xbff);
    else
        poll_joy2_active(0x3000);

    if (g_85a9c == 0x3000) {
        g_85a9c = g_85aa4;
        g_85aa0 = g_85aa8;
        g_85a60++;
        if (g_85a60 > 2) {
            g_85a5c = 0;
            g_656d8(g_85a64, 2000);
            g_656d8(g_85a68, 2000);
        }
    } else {
        if (!g_85a5c) {
            g_85a5c = 1;
            g_85aa4 = g_85a9c;
            g_85aa8 = g_85aa0;
            g_656d8(g_85a64, 100);
            g_656d8(g_85a68, 125);
        }
        g_85a60 = 0;
    }
}

void t_65b70(void)
{
}
