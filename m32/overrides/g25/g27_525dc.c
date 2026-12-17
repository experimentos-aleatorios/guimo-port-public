#include <stdint.h>
#include <string.h>
extern "C" {
extern unsigned char g_525b7[];
extern bool guimo_hal_overscan_begin_menu_frame(uint8_t **out_buf, int32_t *out_w, int32_t *out_h);
extern bool guimo_hal_hires_font_available(void);
extern void guimo_hal_hires_text_begin(int32_t virt_w, int32_t virt_h);
extern void guimo_hal_hires_text_glyph(uint8_t ch, int32_t x, int32_t y, int32_t orig_w, int32_t orig_h);
}
/* cand_argon.c -- bw21_525dc (0x525dc, src/g25/g27.c)
 * Zero-steering candidate: 0 volatile, 0 asm, 0 register pins, 0 _g_0.
 */

typedef unsigned char  u8;
typedef unsigned short u16;

typedef struct { u8 r, g, b; } save3_t;
typedef struct { u8 pad[0x6ec4]; save3_t pal[4][256]; } ctx_pal_t;
typedef struct { int b[0x60]; } wave_t;

extern int g_8512c;
extern int g_7512c[];
extern double g_732ac[];

extern double g_525c8;
extern float  g_525d0;
extern float g_525d4[];

extern u8 g_85135, g_8516d, g_85150, g_8517c;
extern u8 g_85180, g_85184, g_851fc, g_85204;

extern "C" {
extern void  g_9734(void *p);
extern void *g_667b0(int size);
extern void  g_67818(void *dst, int c, int n);
extern int   g_2870(void *path, void *name);
extern int   g_1f60(void *path, void *name, void *buf, int, int);
extern void  g_4550(void *obj, int on);
extern void  g_4220(void *obj);
extern void  g_3890(void *obj, int zero);
extern void  g_3a10(void *obj, void *rec);
extern void  g_4770(void *obj);
extern void  g_41d0(void *obj);
extern void  g_6942c(void *dst, void *src, int n);
extern void  g_42a0(void *obj, void *src, int x, int y, int a, int b);
extern void  g_4630(void *obj, int on);
extern void  g_65e80(int on, int *a, int *b, int *c, int *d, int *e, int *f);
extern void  g_6679c(void *p);
}

#define STR_INFO ((void *)g_525b7)

static void blit_spr_ov_525dc(uint8_t *dst_buf, int32_t dst_w, int32_t dst_h,
                              const uint8_t *spr, int32_t x, int32_t y,
                              int32_t r_min, int32_t r_max)
{
    if (!dst_buf || !spr || dst_w <= 0 || dst_h <= 0)
        return;
    int32_t w = (int32_t)(*(const uint16_t *)spr);
    int32_t h = (int32_t)spr[2];
    if (w <= 0 || h <= 0)
        return;
    if (r_min < 0) r_min = 0;
    if (r_max <= 0 || r_max > h) r_max = h;
    int32_t x0 = (x < 0) ? -x : 0;
    int32_t y0 = (y + r_min < 0) ? -y : r_min;
    int32_t x1 = (x + w > dst_w) ? (dst_w - x) : w;
    int32_t y1 = (y + r_max > dst_h) ? (dst_h - y) : r_max;
    if (x0 >= x1 || y0 >= y1)
        return;
    const uint8_t *pix = spr + 4;
    for (int32_t r = y0; r < y1; r++) {
        const uint8_t *sr = pix + r * w + x0;
        uint8_t *dr = dst_buf + (y + r) * dst_w + (x + x0);
        int32_t span = x1 - x0;
        for (int32_t c = 0; c < span; c++) {
            uint8_t px = sr[c];
            if (px != 0)
                dr[c] = px;
        }
    }
}

extern "C" void t_525dc(char *ctx)
{
    int   col_mode;
    int   i0;
    int   txt_y;
    int   ypos;
    int   ov_inited = 0;
    int32_t ov_prev_h = 0;
    int32_t ov_max_y = 0xc8;
    char *txtbuf;
    char *colbuf;
    char *rowbuf;
    float phase;
    int   pickb;
    int   pick4;
    int   cx = 0xa0;
    int   cy = 0x34;
    save3_t rot;
    int   wave[96];
    int   i, k, x, y;
    unsigned char bl;
    int   v14, endy;
    char *q;
    int   i1, w, end, gx;

    col_mode = 1;
    ypos = 0xc8;
    phase = 0.0f;

    if (g_8512c <= 0x3fff)
        pickb = g_7512c[g_8512c++] % 0xb;
    else {
        g_8512c = 0;
        pickb = g_7512c[0] % 0xb;
    }
    if (g_8512c <= 0x3fff)
        pick4 = g_7512c[g_8512c++] % 4;
    else {
        g_8512c = 0;
        pick4 = g_7512c[0] % 4;
    }

    g_9734(ctx + 0x4e6c);

    colbuf = (char *)g_667b0(0x8004);
    if (!colbuf) goto fail;
    g_67818(colbuf + 4, 0, 0x8000);
    *(u16 *)(colbuf + 2) = 0x80;
    *(u16 *)(colbuf + 0) = 0x80;

    rowbuf = (char *)g_667b0(0x8004);
    if (!rowbuf) goto fail;
    g_67818(rowbuf + 4, 0, 0x8000);
    *(u16 *)(rowbuf + 2) = 0x80;
    *(u16 *)(rowbuf + 0) = 0x80;

    for (i = 0; i < 96; i++) {
        wave[i] = (int)(g_732ac[(int)phase] * g_525c8);
        phase += g_525d4[0];
        if (!(phase < g_525d0)) phase -= g_525d0;
    }

    k = g_2870(ctx + 0x624, STR_INFO);
    if (k <= 0) goto fail;
    txtbuf = (char *)g_667b0(k);
    if (!txtbuf) goto fail;
    if (g_1f60(ctx + 0x624, STR_INFO, txtbuf, 0, k) != 1) goto fail;

    g_4550(ctx + 4, 1);
    g_4220(ctx + 4);
    g_3890(ctx + 4, 0);
    g_3a10(ctx + 4, ctx + 0x6ec4 + pick4 * 0x300);
    g_4770(ctx + 4);
    g_41d0(ctx + 4);

    do {
        int m0, m1, m2, m3, m4, m5;
        int v;

        colbuf += 0x14;
        *(int *)(ctx + 0x5c54 + pickb * 4) += 4;
        i = 0;
        v14 = (int)colbuf;
        for (; i < 96; i++) {
            x = 0;
            y = (0x50 - wave[i]) * 0x60;
            if (x < (wave[i] + 0x10) * 0x80) {
                q = (char *)v14;
                do {
                    q[x] = *(char *)(*(int *)(ctx + 0x5c54 + pickb * 4) + i + y);
                    x += 0x80;
                    y += 0x60;
                } while (x < (wave[i] + 0x10) * 0x80);
            }
            x = (wave[i] + 0x10) * 0x80;
            y = 0;
            if (x < (wave[i] + 0x70) * 0x80) {
                q = (char *)v14;
                do {
                    if (x >= 0)
                        q[x] = *(char *)(*(int *)(ctx + 0x5c54 + pickb * 4) + i + y);
                    x += 0x80;
                    y += 0x60;
                } while (x < (wave[i] + 0x70) * 0x80);
            }
            x = (wave[i] + 0x70) * 0x80;
            y = 0;
            if (x <= 0x3fff && y < 0x2400) {
                q = (char *)v14;
                do {
                    q[x] = *(char *)(*(int *)(ctx + 0x5c54 + pickb * 4) + i + y);
                    x += 0x80;
                    y += 0x60;
                } while (x <= 0x3fff && y < 0x2400);
            }
            v14++;
        }
        *(int *)(ctx + 0x5c54 + pickb * 4) -= 4;

        rowbuf += 0x804;
        colbuf += 0x800;
        {
            char *pp, *qq;
            char *dst;
            i = 0;
            pp = colbuf;
            qq = rowbuf;
            v14 = 0;
            for (; i < 96; pp += 0x80, qq += 0x80, v14 += 0x80, i++) {
                g_67818(qq, 0, wave[i] + 0x10);
                dst = rowbuf + wave[i];
                dst = v14 + dst + 0x10;
                __builtin_memcpy(dst, pp, 0x70 - wave[i]);
                g_67818(qq + (wave[i] + 0x70), 0, wave[i] + 0x10);
            }
        }
        rowbuf -= 0x804;
        colbuf -= 0x814;

        memmove(wave, wave + 1, 95 * sizeof(int));
        wave[95] = (int)(g_525c8 * g_732ac[(int)phase]);
        phase += g_525d4[0];
        if (!(phase < g_525d0)) phase -= g_525d0;

        uint8_t *ov_buf = 0;
        int32_t ov_w = 0, ov_h = 0;
        if (guimo_hal_overscan_begin_menu_frame(&ov_buf, &ov_w, &ov_h)) {
            if (!ov_inited) {
                ypos = ov_h;
                ov_prev_h = ov_h;
                ov_inited = 1;
            } else if (ov_h != ov_prev_h) {
                ypos += (ov_h - ov_prev_h) / 2;
                ov_prev_h = ov_h;
            }
            ov_max_y = ov_h;

            memset(ov_buf, 0, (size_t)ov_w * (size_t)ov_h);
            int32_t anchor_x = (ov_w - 320) / 2 + cx;
            int32_t anchor_y = (ov_h - 200) / 2 + cy;
            int32_t start_tx = anchor_x;
            while (start_tx + 32 > 0)
                start_tx -= 0x60;
            int32_t start_ty = anchor_y;
            while (start_ty + 16 > 0)
                start_ty -= 0x60;
            for (int32_t ty = start_ty; ty + 16 < ov_h; ty += 0x60) {
                for (int32_t tx = start_tx; tx < ov_w; tx += 0x60) {
                    blit_spr_ov_525dc(ov_buf, ov_w, ov_h, (const uint8_t *)rowbuf,
                                      tx, ty, 16, 112);
                }
            }

            bool hf = guimo_hal_hires_font_available();
            if (hf)
                guimo_hal_hires_text_begin(ov_w, ov_h);
            txt_y = ypos;
            end = 0;
            if (*txtbuf != 0x5f) {
                for (;;) {
                    i1 = end;
                    i0 = end;
                    w = 0;
                    while (txtbuf[i1] != 0x0a && txtbuf[i1] != 0x0d && txtbuf[i1] != 0) {
                        w += *(u16 *)(*(char **)(ctx + 0x5808 + (int)(signed char)txtbuf[i1] * 4)) + 1;
                        i1++;
                    }
                    gx = (ov_w - w) / 2;
                    for (i = i0; i < i1; i++) {
                        int32_t gw = (int32_t)(*(u16 *)(*(char **)(ctx + 0x5808 + (int)(signed char)txtbuf[i] * 4)));
                        if (hf) {
                            guimo_hal_hires_text_glyph((uint8_t)txtbuf[i], gx, txt_y, gw, 28);
                        } else {
                            blit_spr_ov_525dc(ov_buf, ov_w, ov_h,
                                              (const uint8_t *)(*(char **)(ctx + 0x5808 + (int)(signed char)txtbuf[i] * 4)),
                                              gx, txt_y, 0, 0);
                        }
                        gx += gw + 1;
                    }
                    if (i0 != i1) txt_y += 0x1e;
                    end = i1 + 1;
                    if (txtbuf[end] == 0x5f) break;
                }
            }
        } else {
            ov_max_y = 0xc8;
            g_42a0(ctx + 4, rowbuf, cx,        cy,        0, 0);
            g_42a0(ctx + 4, rowbuf, cx - 0x60, cy - 0x60, 0, 0);
            g_42a0(ctx + 4, rowbuf, cx - 0x60, cy,        0, 0);
            g_42a0(ctx + 4, rowbuf, cx - 0x60, cy + 0x60, 0, 0);
            g_42a0(ctx + 4, rowbuf, cx + 0x60, cy - 0x60, 0, 0);
            g_42a0(ctx + 4, rowbuf, cx + 0x60, cy,        0, 0);
            g_42a0(ctx + 4, rowbuf, cx + 0x60, cy + 0x60, 0, 0);
            g_42a0(ctx + 4, rowbuf, cx,        cy - 0x60, 0, 0);
            g_42a0(ctx + 4, rowbuf, cx,        cy + 0x60, 0, 0);
            g_42a0(ctx + 4, rowbuf, cx - 0xc0, cy - 0x60, 0, 0);
            g_42a0(ctx + 4, rowbuf, cx - 0xc0, cy,        0, 0);
            g_42a0(ctx + 4, rowbuf, cx - 0xc0, cy + 0x60, 0, 0);

            bool hf = guimo_hal_hires_font_available();
            if (hf)
                guimo_hal_hires_text_begin(320, 200);
            txt_y = ypos;
            end = 0;
            if (*txtbuf != 0x5f) {
                for (;;) {
                    i1 = end;
                    i0 = end;
                    w = 0;
                    while (txtbuf[i1] != 0x0a && txtbuf[i1] != 0x0d && txtbuf[i1] != 0) {
                        w += *(u16 *)(*(char **)(ctx + 0x5808 + (int)(signed char)txtbuf[i1] * 4)) + 1;
                        i1++;
                    }
                    gx = (0x140 - w) / 2;
                    for (i = i0; i < i1; i++) {
                        int32_t gw = (int32_t)(*(u16 *)(*(char **)(ctx + 0x5808 + (int)(signed char)txtbuf[i] * 4)));
                        if (hf) {
                            guimo_hal_hires_text_glyph((uint8_t)txtbuf[i], gx, txt_y, gw, 28);
                        } else {
                            g_42a0(ctx + 4,
                                   *(char **)(ctx + 0x5808 + (int)(signed char)txtbuf[i] * 4),
                                   gx, txt_y, 0, 0);
                        }
                        gx += gw + 1;
                    }
                    if (i0 != i1) txt_y += 0x1e;
                    end = i1 + 1;
                    if (txtbuf[end] == 0x5f) break;
                }
            }
        }
        endy = ypos - txt_y;

        g_41d0(ctx + 4);
        if (col_mode == 1) {
            g_4630(ctx + 4, 1);
            col_mode = 0;
        }

        rot = ((ctx_pal_t *)ctx)->pal[pick4][0x80];
        memmove(&((ctx_pal_t *)ctx)->pal[pick4][0x80],
                &((ctx_pal_t *)ctx)->pal[pick4][0x81], 0x17d);
        ((ctx_pal_t *)ctx)->pal[pick4][0xff] = rot;
        g_3a10(ctx + 4, ((ctx_pal_t *)ctx)->pal[pick4]);

        bl = 0;
        if (*(int *)(ctx + 0x4e6c) == 1)
            g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
        if (g_85135 == 1)
            goto set_bl1;
        if (*(int *)(ctx + 0x4e6c) == 1) {
            g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
            if (m4 == 1) v = 1;
            else v = g_8516d;
        } else {
            v = g_8516d;
        }
        if (v == 1)
            goto set_bl1;
        if (*(int *)(ctx + 0x4e6c) == 1)
            g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
        if (g_85150 != 1)
            goto skip_bl1;
    set_bl1:
        bl = 1;
    skip_bl1:;
        if (bl) goto finish;

        {
            unsigned char bl2 = 0;
            if (*(int *)(ctx + 0x4e6c) == 1) {
                g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
                if (m0 == 1) v = 1;
                else v = g_851fc;
            } else {
                v = g_851fc;
            }
            if (v == 1)
                goto set_bl2;
            if (*(int *)(ctx + 0x4e6c) == 1)
                g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
            if (g_8517c != 1)
                goto skip_bl2;
        set_bl2:
            bl2 = 1;
        skip_bl2:;
            if (bl2) {
                ypos += 3;
            } else {
                unsigned char bl3 = 0;
                if (*(int *)(ctx + 0x4e6c) == 1) {
                    g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
                    if (m1 == 1) v = 1;
                    else v = g_85204;
                } else {
                    v = g_85204;
                }
                if (v == 1)
                    goto set_bl3;
                if (*(int *)(ctx + 0x4e6c) == 1)
                    g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
                if (g_85180 == 1)
                    goto set_bl3;
                if (*(int *)(ctx + 0x4e6c) == 1)
                    g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
                if (g_85184 != 1)
                    goto skip_bl3;
            set_bl3:
                bl3 = 1;
            skip_bl3:;
                if (bl3) ypos -= 3;
                else     ypos -= 1;
            }
        }

        if (ypos > ov_max_y) ypos = ov_max_y;
        g_9734(ctx + 0x4e6c);
    } while (ypos > endy);

finish:
    g_4550(ctx + 4, 1);
    g_4220(ctx + 4);
    g_6679c(colbuf);
    g_6679c(rowbuf);
    g_6679c(txtbuf);

fail:
    return;
}
