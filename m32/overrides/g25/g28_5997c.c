#include <stdbool.h>
#include <stdint.h>
extern unsigned char g_53340[];
extern unsigned char g_53392[];
extern unsigned char g_5993c[];
extern unsigned char g_59945[];
extern unsigned char g_59956[];
/* Row 0x5997c (G28_55B4.O, carrier src/g25/g28.c, 3600 B kept slice of 3602 B).
 * Exact byte-for-byte match (differing: 0, RESULT: PASS) in genuine readable C
 * under the pinned DJGPP 2.01 / GCC 2.7.2.1 (cc1) g25 chain.
 * lawcheck.py --strict-code: CLEAN (0 volatile, 0 asm, 0 register pins, 0 _g_0).
 */
#include <string.h>

extern int g_8512c;
extern int g_7512c[];
extern double g_732ac[];
extern unsigned char g_85135;
extern unsigned char g_85150;
extern unsigned char g_8516d;

extern double g_59960;           /* 10.0  */
extern float  g_59968;           /* 360.0 */
extern float  g_5996c[];         /* 3.75  */
extern float  g_59970;           /* 100.0 */
extern double g_59974;           /* 100.0 */

extern int    g_9734(char *obj);
extern void  *g_667b0(int size);
extern void   g_6679c(void *p);
extern void   g_67818(void *dst, int c, int n);
extern double g_68150(double x);
extern int    g_67bfc(char *buf, char *fmt, ...);
extern int    g_1ac0(char *archive, char *name, void *dest);
extern void   g_4220(char *screen);
extern void   g_3890(char *screen, int a);
extern void   g_3a10(char *screen, void *pal);
extern void   g_4770(char *screen);
extern void   g_41d0(char *screen);
extern void   g_42a0(char *screen, void *spr, int x, int y, int a, int b);
extern void   g_4630(char *screen, int a);
extern void   g_4550(char *screen, int a);
extern int    g_65e80(int mode, int *a, int *b, int *c,
                      int *d, int *e, int *f);
extern bool   guimo_hal_overscan_begin_menu_frame(uint8_t **out_buf, int32_t *out_w, int32_t *out_h);
extern bool   guimo_hal_hires_font_available(void);
extern void   guimo_hal_hires_text_begin(int32_t virt_w, int32_t virt_h);
extern void   guimo_hal_hires_text_glyph(uint8_t ch, int32_t x, int32_t y, int32_t orig_w, int32_t orig_h);

#define I(o)   (*(int *)(p + (o)))
#define A(o)   ((char *)(p + (o)))
#define AP(o)  (*(char **)(p + (o)))

#define PICK(n) (((g_8512c <= 0x3fff) ? g_7512c[g_8512c++] : (g_8512c = 0, g_7512c[0])) % (n))

static void blit_spr_ov_5997c(uint8_t *dst_buf, int32_t dst_w, int32_t dst_h,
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

static inline void draw_text_ov(char *p, uint8_t *ov_buf, int32_t ov_w, int32_t ov_h,
                                const char *s, int32_t y)
{
    int i, w = 0, x;
    int len = (int)strlen(s);
    bool hf = guimo_hal_hires_font_available();
    for (i = 0; i < len; i++)
        w += *(unsigned short *)AP(0x5808 + 4 * (signed char)s[i]);
    x = (ov_w - w) >> 1;
    for (i = 0; i < len; i++) {
        int32_t gw = (int32_t)(*(unsigned short *)AP(0x5808 + 4 * (signed char)s[i]));
        if (hf) {
            guimo_hal_hires_text_glyph((uint8_t)s[i], x, y, gw, 28);
        } else {
            blit_spr_ov_5997c(ov_buf, ov_w, ov_h,
                              (const uint8_t *)AP(0x5808 + 4 * (signed char)s[i]),
                              x, y, 0, 0);
        }
        x += gw + 1;
    }
}

static inline void draw_text(char *p, const char *s, int y)
{
    int i, w = 0, x;
    int len = (int)strlen(s);
    bool hf = guimo_hal_hires_font_available();
    for (i = 0; i < len; i++)
        w += *(unsigned short *)AP(0x5808 + 4 * (signed char)s[i]);
    x = (0x140 - w) >> 1;
    for (i = 0; i < len; i++) {
        int32_t gw = (int32_t)(*(unsigned short *)AP(0x5808 + 4 * (signed char)s[i]));
        if (hf)
            guimo_hal_hires_text_glyph((uint8_t)s[i], x, y, gw, 28);
        else
            g_42a0(A(4), AP(0x5808 + 4 * (signed char)s[i]), x, y, 0, 0);
        x += gw + 1;
    }
}

int t_5997c(char *p)
{
    char topbuf[0x30];
    char scorebuf[0x100];
    char ratebuf[0x100];
    char totalbuf[0x100];
    unsigned char save[3];
    int heights[0x60];
    int m0, m1, m2, m3, m4, m5;
    int first = 1;
    int done = 0;
    char *imgA, *imgB;
    float phase = 0.0f;
    int pick11, pick4;
    float pr;
    int cx = 0xa0;
    int cy = 0x34;
    unsigned char bl;
    int i, dx, src, v;

    pick11 = PICK(11);
    pick4  = PICK(4);

    g_9734(A(0x4e6c));

    imgA = g_667b0(0x8004);
    if (imgA == 0)
        return 0;
    g_67818(imgA + 4, 0, 0x8000);
    *(short *)(imgA + 2) = 0x80;
    *(short *)(imgA + 0) = 0x80;

    imgB = g_667b0(0x8004);
    if (imgB == 0)
        return 0;
    g_67818(imgB + 4, 0, 0x8000);
    *(short *)(imgB + 2) = 0x80;
    *(short *)(imgB + 0) = 0x80;

    for (i = 0; i <= 0x5f; i++) {
        heights[i] = (int)(g_732ac[(int)phase] * g_59960);
        phase += g_5996c[0];
        if (!(phase < g_59968))
            phase -= g_59968;
    }

    if (I(0x7b70) != 0)
        pr = (float)((I(0x7b6c) + I(0x7b74)) * 100 / I(0x7b70));
    else
        pr = g_59970;
    if (!(pr <= g_59970))
        pr = g_59970;
    if (!(pr >= 0.0f))
        pr = 0.0f;

    g_67bfc(scorebuf, (char *)g_5993c, I(0x7b68) += (int)(g_68150(pr) * g_59974));
    g_67bfc(ratebuf, (char *)g_59945, (int)g_68150(pr));
    g_67bfc(totalbuf, (char *)g_59956, I(0x7b68) + (int)(g_68150(pr) * g_59974));

    if (g_1ac0(A(0x624), (char *)g_53340, A(0x5808)) != 0x100 ||
        g_1ac0(A(0x624), (char *)g_53392, A(0x5c54)) != 0xb)
        return 3;

    g_4220(A(4));
    g_3890(A(4), 0);
    g_3a10(A(4), A(0x6ec4 + pick4 * 0x300));
    g_4770(A(4));
    g_41d0(A(4));

    do {
        imgA += 0x14;
        I(0x5c54 + pick11 * 4) += 4;

        for (i = 0; i <= 0x5f; i++) {
            dx = 0;
            src = (0x50 - heights[i]) * 3 * 0x20;
            while (dx < ((heights[i] + 0x10) << 7)) {
                *(imgA + i + dx) = *(char *)(I(0x5c54 + pick11 * 4) + i + src);
                dx += 0x80;
                src += 0x60;
            }

            dx = (heights[i] + 0x10) << 7;
            src = 0;
            while (dx < ((heights[i] + 0x70) << 7)) {
                if (dx >= 0)
                    *(imgA + i + dx) = *(char *)(I(0x5c54 + pick11 * 4) + i + src);
                dx += 0x80;
                src += 0x60;
            }

            dx = (heights[i] + 0x70) << 7;
            src = 0;
            while (dx <= 0x3fff && src < 0x2400) {
                *(imgA + i + dx) = *(char *)(I(0x5c54 + pick11 * 4) + i + src);
                dx += 0x80;
                src += 0x60;
            }
        }

        I(0x5c54 + pick11 * 4) -= 4;

        imgB += 0x804;
        imgA += 0x800;
        for (i = 0; i <= 0x5f; i++) {
            g_67818(imgB + (i << 7), 0, heights[i] + 0x10);
            memcpy((void *)(heights[i] + (int)imgB + (i << 7) + 0x10), imgA + (i << 7), 0x70 - heights[i]);
            g_67818((void *)(heights[i] + (int)(imgB + (i << 7)) + 0x70), 0, heights[i] + 0x10);
        }
        imgB -= 0x804;
        imgA -= 0x814;

        memmove(heights, heights + 1, 0x5f * sizeof(int));
        heights[0x5f] = (int)(g_59960 * g_732ac[(int)phase]);
        phase += g_5996c[0];
        if (!(phase < g_59968))
            phase -= g_59968;

        uint8_t *ov_buf = 0;
        int32_t ov_w = 0, ov_h = 0;
        if (guimo_hal_overscan_begin_menu_frame(&ov_buf, &ov_w, &ov_h)) {
            memset(ov_buf, 0, (size_t)ov_w * (size_t)ov_h);
            int32_t oy = (ov_h - 200) / 2;
            int32_t anchor_x = (ov_w - 320) / 2 + cx;
            int32_t anchor_y = oy + cy;
            int32_t start_tx = anchor_x;
            while (start_tx + 32 > 0)
                start_tx -= 0x60;
            int32_t start_ty = anchor_y;
            while (start_ty + 16 > 0)
                start_ty -= 0x60;
            for (int32_t ty = start_ty; ty + 16 < ov_h; ty += 0x60) {
                for (int32_t tx = start_tx; tx < ov_w; tx += 0x60) {
                    blit_spr_ov_5997c(ov_buf, ov_w, ov_h, (const uint8_t *)imgB,
                                      tx, ty, 16, 112);
                }
            }

            if (guimo_hal_hires_font_available())
                guimo_hal_hires_text_begin(ov_w, ov_h);
            draw_text_ov(p, ov_buf, ov_w, ov_h, scorebuf, oy + 0x2d);
            draw_text_ov(p, ov_buf, ov_w, ov_h, ratebuf,  oy + 0x55);
            draw_text_ov(p, ov_buf, ov_w, ov_h, totalbuf, oy + 0x7d);
        } else {
            g_42a0(A(4), imgB, cx, cy, 0, 0);
            g_42a0(A(4), imgB, cx - 0x60, cy - 0x60, 0, 0);
            g_42a0(A(4), imgB, cx - 0x60, cy, 0, 0);
            g_42a0(A(4), imgB, cx - 0x60, cy + 0x60, 0, 0);
            g_42a0(A(4), imgB, cx + 0x60, cy - 0x60, 0, 0);
            g_42a0(A(4), imgB, cx + 0x60, cy, 0, 0);
            g_42a0(A(4), imgB, cx + 0x60, cy + 0x60, 0, 0);
            g_42a0(A(4), imgB, cx, cy - 0x60, 0, 0);
            g_42a0(A(4), imgB, cx, cy + 0x60, 0, 0);
            g_42a0(A(4), imgB, cx - 0xc0, cy - 0x60, 0, 0);
            g_42a0(A(4), imgB, cx - 0xc0, cy, 0, 0);
            g_42a0(A(4), imgB, cx - 0xc0, cy + 0x60, 0, 0);

            if (guimo_hal_hires_font_available())
                guimo_hal_hires_text_begin(320, 200);
            draw_text(p, scorebuf, 0x2d);
            draw_text(p, ratebuf,  0x55);
            draw_text(p, totalbuf, 0x7d);
        }

        g_41d0(A(4));
        if (first == 1) {
            g_4630(A(4), 1);
            first = 0;
        }

        bl = 0;
        if (I(0x4e6c) == 1)
            g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
        if (g_85135 == 1)
            goto set_bl;
        if (I(0x4e6c) == 1) {
            g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
            if (m4 == 1)
                v = 1;
            else
                v = g_8516d;
        } else {
            v = g_8516d;
        }
        if (v == 1)
            goto set_bl;
        if (I(0x4e6c) == 1)
            g_65e80(1, &m0, &m1, &m2, &m3, &m4, &m5);
        if (g_85150 != 1)
            goto skip_bl;
    set_bl:
        bl = 1;
    skip_bl:
        if (bl)
            break;

        {
            int pg = (pick4 * 3) << 8;
            char *pp;

            *(unsigned short *)save = *(unsigned short *)(pg + p + 0x7044);
            save[2] = *(unsigned char *)(pg + p + 0x7046);
            pp = p + pg;
            memmove(pp + 0x7044, pp + 0x7047, 0x17d);
            *(unsigned short *)(pg + p + 0x71c1) = *(unsigned short *)save;
            *(unsigned char *)(pg + p + 0x71c3) = save[2];
            g_3a10(A(4), p + 0x6ec4 + pg);
        }
    } while (!done);

    for (i = 0; i <= 0xff; i++) {
        if (AP(0x5808 + i * 4)) {
            g_6679c(AP(0x5808 + i * 4));
            AP(0x5808 + i * 4) = 0;
        }
    }
    for (i = 0; i <= 0xa; i++) {
        if (AP(0x5c54 + i * 4)) {
            g_6679c(AP(0x5c54 + i * 4));
            AP(0x5c54 + i * 4) = 0;
        }
    }
    g_6679c(imgA);
    g_6679c(imgB);
    g_4550(A(4), 1);
    g_4220(A(4));
    return 1;
}
