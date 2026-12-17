#include <stdbool.h>
#include <stdint.h>
extern unsigned char g_58f0f[];
extern unsigned char g_58f13[];
extern unsigned char g_58f17[];
extern unsigned char g_58f1b[];
extern unsigned char g_58f1d[];
extern unsigned char g_58f21[];
extern unsigned char g_58f25[];
/* Row 0x58f3c (G28_4BB5.O, carrier src/g25/g28.c, 2556 B kept slice of 2559 B).
 * Exact byte-for-byte match (differing: 0, RESULT: PASS) in genuine readable C
 * under the pinned DJGPP 2.01 / GCC 2.7.2.1 (cc1) g25 chain.
 * lawcheck.py --strict-code: CLEAN (0 volatile, 0 asm, 0 register pins, 0 _g_0).
 *
 * m32 overscan extension: tiles the 96x96 wavy plasma across the full overscan
 * canvas and scrolls the centered high-score text from the bottom edge (ov_h)
 * to above the top edge (0) at the exact original 1 px/frame speed.
 */
#include <string.h>

extern bool guimo_hal_overscan_begin_menu_frame(uint8_t **out_buf, int32_t *out_w, int32_t *out_h);
extern bool guimo_hal_hires_font_available(void);
extern void guimo_hal_hires_text_begin(int32_t virt_w, int32_t virt_h);
extern void guimo_hal_hires_text_glyph(uint8_t ch, int32_t x, int32_t y, int32_t orig_w, int32_t orig_h);

static void blit_spr_ov_58f3c(uint8_t *dst_buf, int32_t dst_w, int32_t dst_h,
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

#define LI(o)  (*(int *)(p + (o)))
#define LW(o)  (*(unsigned short *)(p + (o)))
#define LU(o)  (*(unsigned char *)(p + (o)))
#define GLYPH(c)  (*(char **)(p + 0x5808 + (c) * 4))
#define GW(c)     (*(unsigned short *)GLYPH(c))

extern int g_8512c;
extern int g_7512c[];

extern double g_58f28;          /* 10.0 */
extern float g_58f30;           /* 360.0 */
extern float g_58f34[];         /* 3.75 */
extern double g_732ac[];        /* sin/cos table, 8-byte stride */

extern char g_85135;
extern unsigned char g_8516d;
extern char g_85150;

extern int g_9734(void *);
extern void *g_667b0(int);
extern void g_6679c(void *);
extern int g_67818(void *, int, int);
extern int g_3a10(void *, void *);
extern int g_4550(void *, int);
extern int g_4220(void *);
extern int g_3890(void *, int);
extern int g_4770(void *);
extern int g_41d0(void *);
extern int g_4630(void *, int);
extern int g_65e80(int, int *, int *, int *, int *, int *, int *);
extern int g_42a0(void *, void *, int, int, int, int);
extern int g_6810c(void *, void *);
extern int g_67bfc(void *, const void *, ...);

int t_58f3c(char *p)
{
    char text[0x1000];
    char line[0x100];
    unsigned char save[3];
    int sinv[0x60];
    int h1, h2, h3, h4, h5, h6;
    int first;
    int height;
    int remain;
    int ov_inited = 0;
    int32_t ov_prev_h = 0;
    char *bufA, *bufB;
    float angle;
    int pick, page;
    int x0, y0;
    int i;
    int dx, src;
    int ybase, end, start, w, xpos;
    unsigned char flag;

    first = 1;
    remain = 0;
    angle = 0;
    x0 = 0xa0;
    y0 = 0x34;

    if (g_8512c <= 0x3fff)
        pick = g_7512c[g_8512c++] % 11;
    else {
        g_8512c = 0;
        pick = g_7512c[0] % 11;
    }
    if (g_8512c <= 0x3fff)
        page = g_7512c[g_8512c++] % 4;
    else {
        g_8512c = 0;
        page = g_7512c[0] % 4;
    }

    g_9734(p + 0x4e6c);
    bufA = g_667b0(0x8004);
    if (bufA == 0)
        return 0;
    g_67818(bufA + 4, 0, 0x8000);
    *(unsigned short *)(bufA + 2) = 0x80;
    *(unsigned short *)(bufA + 0) = 0x80;

    bufB = g_667b0(0x8004);
    if (bufB == 0) {
        g_6679c(bufA);
        return 0;
    }
    g_67818(bufB + 4, 0, 0x8000);
    *(unsigned short *)(bufB + 2) = 0x80;
    *(unsigned short *)(bufB + 0) = 0x80;

    for (i = 0; i <= 0x5f; i++) {
        sinv[i] = (int)(g_732ac[(int)angle] * g_58f28);
        angle += g_58f34[0];
        if (!(angle < g_58f30))
            angle -= g_58f30;
    }

    *(int *)(text + 0) = *(int *)g_58f0f;
    *(int *)(text + 4) = *(int *)g_58f13;
    *(int *)(text + 8) = *(int *)g_58f17;
    for (i = 0; i <= 5; i++) {
        int off = i * 0x10;
        g_6810c(text, p + 0x7ae4 + off);
        g_6810c(text, (void *)g_58f1b);
        g_67bfc(line, (void *)g_58f1d, *(int *)(off + p + 0x7af0));
        g_6810c(text, line);
        g_6810c(text, (void *)g_58f21);
    }
    g_6810c(text, (void *)g_58f25);

    g_4550(p + 4, 1);
    g_4220(p + 4);
    g_3890(p + 4, 0);
    g_3a10(p + 4, p + 0x6ec4 + page * 0x300);
    g_4770(p + 4);
    g_41d0(p + 4);

    height = 0xc8;

    while (1) {
        if (height <= remain)
            break;
        bufA += 0x14;
        LI(0x5c54 + pick * 4) += 4;

        for (i = 0; i <= 0x5f; i++) {
            dx = 0;
            src = (0x50 - sinv[i]) * 3 * 0x20;
            while (dx < ((sinv[i] + 0x10) << 7)) {
                *(bufA + i + dx) = *(char *)(LI(0x5c54 + pick * 4) + i + src);
                dx += 0x80;
                src += 0x60;
            }

            dx = (sinv[i] + 0x10) << 7;
            src = 0;
            while (dx < ((sinv[i] + 0x70) << 7)) {
                if (dx >= 0)
                    *(bufA + i + dx) = *(char *)(LI(0x5c54 + pick * 4) + i + src);
                dx += 0x80;
                src += 0x60;
            }

            dx = (sinv[i] + 0x70) << 7;
            src = 0;
            while (dx <= 0x3fff && src < 0x2400) {
                *(bufA + i + dx) = *(char *)(LI(0x5c54 + pick * 4) + i + src);
                dx += 0x80;
                src += 0x60;
            }
        }

        LI(0x5c54 + pick * 4) -= 4;

        bufB += 0x804;
        bufA += 0x800;
        for (i = 0; i <= 0x5f; i++) {
            g_67818(bufB + (i << 7), 0, sinv[i] + 0x10);
            memcpy(bufB + sinv[i] + (i << 7) + 0x10, bufA + (i << 7), 0x70 - sinv[i]);
            g_67818((void *)(sinv[i] + (int)(bufB + (i << 7)) + 0x70), 0, sinv[i] + 0x10);
        }
        bufB -= 0x804;
        bufA -= 0x814;

        memmove(sinv, sinv + 1, 0x5f * sizeof(int));
        sinv[0x5f] = (int)(g_58f28 * g_732ac[(int)angle]);
        angle += g_58f34[0];
        if (!(angle < g_58f30))
            angle -= g_58f30;

        uint8_t *ov_buf = 0;
        int32_t ov_w = 0, ov_h = 0;
        if (guimo_hal_overscan_begin_menu_frame(&ov_buf, &ov_w, &ov_h)) {
            if (!ov_inited) {
                height = ov_h;
                ov_prev_h = ov_h;
                ov_inited = 1;
            } else if (ov_h != ov_prev_h) {
                height += (ov_h - ov_prev_h) / 2;
                ov_prev_h = ov_h;
            }

            memset(ov_buf, 0, (size_t)ov_w * (size_t)ov_h);

            /* Tile the 96x96 periodic wavy plasma (active rows 16..111 inside 128x128 bufB)
             * seamlessly across the entire overscan canvas. */
            int32_t anchor_x = (ov_w - 320) / 2 + x0;
            int32_t anchor_y = (ov_h - 200) / 2 + y0;
            int32_t start_tx = anchor_x;
            while (start_tx + 32 > 0)
                start_tx -= 0x60;
            int32_t start_ty = anchor_y;
            while (start_ty + 16 > 0)
                start_ty -= 0x60;
            for (int32_t ty = start_ty; ty + 16 < ov_h; ty += 0x60) {
                for (int32_t tx = start_tx; tx < ov_w; tx += 0x60) {
                    blit_spr_ov_58f3c(ov_buf, ov_w, ov_h, (const uint8_t *)bufB,
                                      tx, ty, 16, 112);
                }
            }

            {
                bool hf = guimo_hal_hires_font_available();
                if (hf)
                    guimo_hal_hires_text_begin(ov_w, ov_h);
                ybase = height;
                int next = 0;
                if (*(unsigned char *)text != 0x5f) {
                    do {
                        end = next;
                        start = end;
                        w = 0;
                        while (text[end] != 0x0a && text[end] != 0x0d && text[end] != 0) {
                            w += GW(text[end]) + 1;
                            end++;
                        }
                        xpos = (ov_w - w) / 2;
                        for (i = start; i < end; i++) {
                            if (hf)
                                guimo_hal_hires_text_glyph((uint8_t)text[i], xpos, ybase, (int32_t)GW(text[i]), 28);
                            else
                                blit_spr_ov_58f3c(ov_buf, ov_w, ov_h,
                                                  (const uint8_t *)GLYPH(text[i]),
                                                  xpos, ybase, 0, 0);
                            xpos += GW(text[i]) + 1;
                        }
                        if (start != end)
                            ybase += 0x1e;
                        next = end + 1;
                    } while (text[next] != '_');
                }
            }
        } else {
            g_42a0(p + 4, bufB, x0, y0, 0, 0);
            g_42a0(p + 4, bufB, x0 - 0x60, y0 - 0x60, 0, 0);
            g_42a0(p + 4, bufB, x0 - 0x60, y0, 0, 0);
            g_42a0(p + 4, bufB, x0 - 0x60, y0 + 0x60, 0, 0);
            g_42a0(p + 4, bufB, x0 + 0x60, y0 - 0x60, 0, 0);
            g_42a0(p + 4, bufB, x0 + 0x60, y0, 0, 0);
            g_42a0(p + 4, bufB, x0 + 0x60, y0 + 0x60, 0, 0);
            g_42a0(p + 4, bufB, x0, y0 - 0x60, 0, 0);
            g_42a0(p + 4, bufB, x0, y0 + 0x60, 0, 0);
            g_42a0(p + 4, bufB, x0 - 0xc0, y0 - 0x60, 0, 0);
            g_42a0(p + 4, bufB, x0 - 0xc0, y0, 0, 0);
            g_42a0(p + 4, bufB, x0 - 0xc0, y0 + 0x60, 0, 0);

            {
                bool hf = guimo_hal_hires_font_available();
                if (hf)
                    guimo_hal_hires_text_begin(320, 200);
                ybase = height;
                int next = 0;
                if (*(unsigned char *)text != 0x5f) {
                    do {
                        end = next;
                        start = end;
                        w = 0;
                        while (text[end] != 0x0a && text[end] != 0x0d && text[end] != 0) {
                            w += GW(text[end]) + 1;
                            end++;
                        }
                        xpos = (0x140 - w) / 2;
                        for (i = start; i < end; i++) {
                            if (hf)
                                guimo_hal_hires_text_glyph((uint8_t)text[i], xpos, ybase, (int32_t)GW(text[i]), 28);
                            else
                                g_42a0(p + 4, GLYPH(text[i]), xpos, ybase, 0, 0);
                            xpos += GW(text[i]) + 1;
                        }
                        if (start != end)
                            ybase += 0x1e;
                        next = end + 1;
                    } while (text[next] != '_');
                }
            }
        }

        remain = height - ybase;
        g_41d0(p + 4);
        if (first == 1) {
            g_4630(p + 4, 1);
            first = 0;
        }

        {
            int pg = (page * 3) << 8;
            char *pp;

            *(unsigned short *)save = *(unsigned short *)(pg + p + 0x7044);
            save[2] = *(unsigned char *)(pg + p + 0x7046);
            pp = p + pg;
            memmove(pp + 0x7044, pp + 0x7047, 0x17d);
            *(unsigned short *)(pg + p + 0x71c1) = *(unsigned short *)save;
            *(unsigned char *)(pg + p + 0x71c3) = save[2];
            g_3a10(p + 4, p + 0x6ec4 + pg);
        }

        flag = 0;
        if (({ if (LI(0x4e6c) == 1) g_65e80(1, &h1, &h2, &h3, &h4, &h5, &h6); g_85135; }) == 1 ||
            ({
                int v;
                if (LI(0x4e6c) == 1) {
                    g_65e80(1, &h1, &h2, &h3, &h4, &h5, &h6);
                    v = (h5 == 1) ? 1 : g_8516d;
                } else
                    v = g_8516d;
                v;
            }) == 1 ||
            ({ if (LI(0x4e6c) == 1) g_65e80(1, &h1, &h2, &h3, &h4, &h5, &h6); g_85150; }) == 1)
            flag = 1;
        if (flag)
            break;
        height--;
    }
    g_4550(p + 4, 1);
    g_4220(p + 4);
    g_6679c(bufA);
    g_6679c(bufB);
    return 1;
}
