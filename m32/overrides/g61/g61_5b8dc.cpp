#include <stdint.h>
#include <string.h>
extern "C" {
extern unsigned char g_5b83d[];
extern unsigned char g_5b849[];
extern unsigned char g_5b855[];
extern unsigned char g_5b861[];
extern unsigned char g_5b86d[];
extern unsigned char g_5b875[];
extern unsigned char g_5b881[];
extern unsigned char g_5b88d[];
extern unsigned char g_5b899[];
extern unsigned char g_5b8a6[];
extern unsigned char g_5b8b0[];
extern unsigned char g_5b8ba[];
extern unsigned char g_5b8c6[];
extern unsigned char g_5b8d0[];
}
/* Row 0x5b8dc..0x5cadf (4,612 B) -- Part 1 of slice 0x5b8dc..0x5d020 (original TU #1).
 * Exact byte-for-byte match (4,612/4,612 B, differing: 0, 0 B tail) under default g61 C++ flags
 * (-x c++ -O3 -Wall -fomit-frame-pointer -m486 -malign-functions=4 -malign-loops=2 -malign-jumps=4).
 * Zero EXTRA_FLAGS, zero __asm__, lawcheck --strict-code CLEAN.
 */
extern "C" {

extern int g_8512c;
extern int g_7512c[];
extern const double g_73dec[];
extern unsigned char g_85135;
extern const char g_74d2c[];

extern int g_2490(void *, const char *, void *);
extern int g_1ac0(void *, const char *, void *);
extern void g_4ad0(void *, const char *);
extern int g_1f60(void *, const char *, void *, int, int);
extern int g_5de50(void *);
extern int g_5db00(void *, int, const char *);
extern int g_2870(void *, const char *);
extern void *g_667b0(int);
extern void g_6679c(void *);
extern void g_5d950(void *, const char *);
extern void g_65438(void);
extern unsigned int g_65448(void);
extern void g_5d990(void *);
extern void g_5d9e0(void *, int);
extern void g_5dbc0(void *, int);
extern void g_4220(void *);
extern void g_3890(void *, int);
extern void g_41d0(void *);
extern void g_3a10(void *, void *);
extern void g_4770(void *);
extern void g_37f0(void *, void *, int);
extern void g_4630(void *, int);
extern void g_4550(void *, int);
extern void g_42a0(void *, void *, int, int, int, int);
extern void g_5dab0(void *);
extern void g_5d9b0(void *);
extern void g_3b10(void *);
extern void g_5dc70(void *, int, int, int);
extern void g_65e80(int, int *, int *, int *, int *, int *, int *);
extern void g_5de40(void *);
extern void g_5ddd0(void *, int);
extern void g_4b40(void *);

extern void g_9234(void *);
extern void g_65368(void);
extern void g_3930(void *);
extern void g_68590(void);
extern void g_6939c(const char *);
extern void g_693c4(int) __attribute__((noreturn));

extern void g_3d60(void *, int, int, int, int, int);
extern int g_67bfc(char *, const char *, ...);
extern int g_2e30(void *, const char *, void *, int, int, int);
extern int g_1570(void *, const char *, const char *);
extern bool guimo_hal_overscan_begin_menu_frame(uint8_t **out_buf, int32_t *out_w, int32_t *out_h);
extern void guimo_hal_overscan_set_dirty_rect(int32_t x, int32_t y, int32_t w, int32_t h);
extern bool guimo_hal_hires_begin_screen_fill_h(const char *asset_name);
extern bool guimo_hal_hires_begin_sprite(const char *asset_name,
                                         int32_t virt_w, int32_t virt_h,
                                         int32_t spr_x, int32_t spr_y,
                                         int32_t spr_w, int32_t spr_h);
extern void guimo_hal_hires_set_sprite_pos(int32_t virt_w, int32_t virt_h,
                                           int32_t spr_x, int32_t spr_y,
                                           int32_t spr_w, int32_t spr_h);
extern void guimo_hal_hires_get_sprite_canvas(int32_t *out_virt_w, int32_t *out_virt_h);
extern void guimo_hal_hires_set_overlay_vga(float alpha, int32_t vga_x, int32_t vga_y);
extern void guimo_hal_hires_set_overlay_vga_screen(float gain, int32_t vga_x, int32_t vga_y);
extern void guimo_hal_hires_set_overlay_overscan(bool enabled);
extern void guimo_hal_hires_end_screen(void);
extern void guimo_hal_hires_set_fade(float brightness);
extern void guimo_hal_hires_set_grayscale(bool enabled);
extern bool guimo_hal_hires_font_available(void);
extern void guimo_hal_hires_text_begin(int32_t virt_w, int32_t virt_h);
extern void guimo_hal_hires_text_glyph(uint8_t ch, int32_t x, int32_t y, int32_t orig_w, int32_t orig_h);
extern bool guimo_hal_poll_events(void);
extern void guimo_hal_delay_ms(uint32_t ms);

#define RND(d)   ((g_8512c <= 0x3fff) ? (g_7512c[g_8512c++] % (d)) : (g_8512c = 0, g_7512c[0] % (d)))
#define GLYPH(c) (*(void **)(p + 0x5808 + (c) * 4))
#define GW(c)    (*(unsigned short *)GLYPH(c))

struct EndPrevRect {
    uint8_t *buf;
    int32_t ov_w, ov_h;
    int32_t x0, y0, x1, y1;
};

static void blit_end_spr_ov(uint8_t *dst_buf, int32_t dst_w, int32_t dst_h,
                            const uint8_t *spr, int32_t x, int32_t y,
                            const uint8_t *remap_tbl)
{
    if (!dst_buf || !spr || dst_w <= 0 || dst_h <= 0)
        return;
    int32_t w = (int32_t)(*(const uint16_t *)spr);
    int32_t h = (int32_t)spr[2];
    if (w <= 0 || h <= 0)
        return;
    int32_t x0 = (x < 0) ? -x : 0;
    int32_t y0 = (y < 0) ? -y : 0;
    int32_t x1 = (x + w > dst_w) ? (dst_w - x) : w;
    int32_t y1 = (y + h > dst_h) ? (dst_h - y) : h;
    if (x0 >= x1 || y0 >= y1)
        return;
    const uint8_t *pix = spr + 4;
    if (!remap_tbl) {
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
    } else {
        for (int32_t r = y0; r < y1; r++) {
            const uint8_t *sr = pix + r * w + x0;
            uint8_t *dr = dst_buf + (y + r) * dst_w + (x + x0);
            int32_t span = x1 - x0;
            for (int32_t c = 0; c < span; c++) {
                uint8_t px = sr[c];
                if (px != 0)
                    dr[c] = remap_tbl[((unsigned int)dr[c] << 8) | px];
            }
        }
    }
}

static void end_union_box(int32_t *bx0, int32_t *by0, int32_t *bx1, int32_t *by1,
                          const uint8_t *spr, int32_t x, int32_t y)
{
    if (!spr)
        return;
    int32_t w = (int32_t)(*(const uint16_t *)spr);
    int32_t h = (int32_t)spr[2];
    if (x < *bx0) *bx0 = x;
    if (y < *by0) *by0 = y;
    if (x + w > *bx1) *bx1 = x + w;
    if (y + h > *by1) *by1 = y + h;
}

static int end_prepare_buf(EndPrevRect prev[3], uint8_t *ov_buf, int32_t ov_w, int32_t ov_h)
{
    int slot = -1;
    for (int k = 0; k < 3; k++) {
        if (prev[k].buf == ov_buf) {
            slot = k;
            break;
        }
    }
    if (slot >= 0 && prev[slot].ov_w == ov_w && prev[slot].ov_h == ov_h) {
        int32_t cx0 = prev[slot].x0, cy0 = prev[slot].y0;
        int32_t cx1 = prev[slot].x1, cy1 = prev[slot].y1;
        if (cx0 < 0) cx0 = 0;
        if (cy0 < 0) cy0 = 0;
        if (cx1 > ov_w) cx1 = ov_w;
        if (cy1 > ov_h) cy1 = ov_h;
        if (cx0 < cx1 && cy0 < cy1) {
            size_t span = (size_t)(cx1 - cx0);
            for (int32_t r = cy0; r < cy1; r++)
                memset(ov_buf + (size_t)r * (size_t)ov_w + (size_t)cx0, 0, span);
        }
    } else {
        memset(ov_buf, 0, (size_t)ov_w * (size_t)ov_h);
        if (slot < 0) {
            for (int k = 0; k < 3; k++) {
                if (!prev[k].buf) {
                    slot = k;
                    break;
                }
            }
            if (slot < 0)
                slot = 0;
        }
        prev[slot].buf = ov_buf;
        prev[slot].ov_w = ov_w;
        prev[slot].ov_h = ov_h;
    }
    return slot;
}

static void end_finish_dirty(EndPrevRect *pr, int32_t ov_w, int32_t ov_h,
                             int32_t bx0, int32_t by0, int32_t bx1, int32_t by1)
{
    if (bx0 < 0) bx0 = 0;
    if (by0 < 0) by0 = 0;
    if (bx1 > ov_w) bx1 = ov_w;
    if (by1 > ov_h) by1 = ov_h;
    if (bx0 >= bx1 || by0 >= by1) {
        pr->x0 = pr->y0 = pr->x1 = pr->y1 = 0;
        guimo_hal_overscan_set_dirty_rect(0, 0, 0, 0);
    } else {
        pr->x0 = bx0; pr->y0 = by0; pr->x1 = bx1; pr->y1 = by1;
        guimo_hal_overscan_set_dirty_rect(bx0, by0, bx1 - bx0, by1 - by0);
    }
}

void t_5b8dc(char *p)
{
    char pal1[0x300];
    char pal2[0x300];
    int x[4];
    int y[4];
    int amp[4];
    int dy[4];
    int ang[4];
    int dang[4];
    int c[4];
    int dc[4];
    void *spr0;
    void *spr1;
    int h1, h2, h3, h4, h5, h6;
    int first;
    int start;
    int ybase;
    int height;
    char *final_txt;
    char *credits_txt;
    int frames;
    int wait_frames;
    int sfx;
    int sz;
    int remain;
    int end, w, xpos, next;
    int i, j;
    int c0c = 0xc;
    int cb7 = 0xb7;
    int c4b = 0x4b;

    g_2490(p + 0x624, (const char *)g_5b83d, &spr0);
    g_2490(p + 0x624, (const char *)g_5b849, &spr1);
    g_2490(p + 0x624, (const char *)g_5b855, p + 0x5c80);
    g_1ac0(p + 0x624, (const char *)g_5b861, p + 0x5c84);
    g_4ad0(p + 4, (const char *)g_5b86d);
    g_1f60(p + 0x624, (const char *)g_5b875, p + 0x5cc4, 0, -1);
    g_1f60(p + 0x624, (const char *)g_5b881, pal1, 0, -1);
    g_1f60(p + 0x624, (const char *)g_5b88d, pal2, 0, -1);
    g_1ac0(p + 0x624, (const char *)g_5b899, p + 0x5808);

    sfx = g_5de50(p + 0x4e8c);
    if (sfx != -1) {
        if (g_5db00(p + 0x4e8c, sfx, (const char *)g_5b8a6) != 1)
            sfx = -1;
    }

    sz = g_2870(p + 0x624, (const char *)g_5b8b0);
    final_txt = (char *)g_667b0(sz);
    g_1f60(p + 0x624, (const char *)g_5b8b0, final_txt, 0, sz);

    sz = g_2870(p + 0x624, (const char *)g_5b8ba);
    credits_txt = (char *)g_667b0(sz);
    g_1f60(p + 0x624, (const char *)g_5b8ba, credits_txt, 0, sz);

    g_5d950(p + 0x4e8c, (const char *)g_5b8c6);
    g_65438();
    g_5d990(p + 0x4e8c);
    g_5d9e0(p + 0x4e8c, 100);
    g_5dbc0(p + 0x4e8c, 100);

    g_4220(p + 4);
    g_3890(p + 4, 0);
    g_41d0(p + 4);
    g_3a10(p + 4, pal1);
    g_4770(p + 4);
    g_37f0(p + 4, spr0, 0);
    bool hires_ship = guimo_hal_hires_begin_screen_fill_h("final00");
    if (hires_ship)
        guimo_hal_hires_set_fade(0.0f);
    g_41d0(p + 4);
    g_4630(p + 4, 1);

    frames = 0;
    do {
        g_41d0(p + 4);
        frames++;
    } while (g_65448() <= 0x3a98);

    g_4550(p + 4, 1);
    if (hires_ship)
        guimo_hal_hires_end_screen();
    g_3890(p + 4, 0);
    g_41d0(p + 4);
    g_3a10(p + 4, pal2);
    g_4770(p + 4);

    const uint8_t *nect_spr = (const uint8_t *)spr1;
    int32_t nect_w = nect_spr ? (int32_t)(*(const uint16_t *)nect_spr) : 151;
    int32_t nect_h = nect_spr ? (int32_t)nect_spr[2] : 195;
    int32_t hr_vw2 = 320, hr_vh2 = 200;
    guimo_hal_hires_get_sprite_canvas(&hr_vw2, &hr_vh2);
    int32_t hr_ox2 = (hr_vw2 - 320) / 2;
    int32_t hr_oy2 = (hr_vh2 - 200) / 2;
    bool hires_nect = guimo_hal_hires_begin_sprite("final01", hr_vw2, hr_vh2,
                                                   hr_ox2 + 0x54, hr_oy2 + 4,
                                                   nect_w, nect_h);
    if (hires_nect)
        guimo_hal_hires_set_fade(0.0f);

    wait_frames = 1;
    first = 1;
    height = 0xc8;
    {
        EndPrevRect prev2[3];
        memset(prev2, 0, sizeof(prev2));
        int ov_inited2 = 0;
        int32_t ov_prev_h2 = 0;
        do {
            uint8_t *ov_buf = 0;
            int32_t ov_w = 0, ov_h = 0;
            if (guimo_hal_overscan_begin_menu_frame(&ov_buf, &ov_w, &ov_h)) {
                if (!ov_inited2) {
                    height = ov_h;
                    ov_prev_h2 = ov_h;
                    ov_inited2 = 1;
                } else if (ov_h != ov_prev_h2) {
                    height += (ov_h - ov_prev_h2) / 2;
                    ov_prev_h2 = ov_h;
                }
                bool hires_font2 = guimo_hal_hires_font_available();
                if (hires_nect) {
                    if (ov_w != hr_vw2 || ov_h != hr_vh2) {
                        hr_vw2 = ov_w;
                        hr_vh2 = ov_h;
                        hr_ox2 = (hr_vw2 - 320) / 2;
                        hr_oy2 = (hr_vh2 - 200) / 2;
                        guimo_hal_hires_set_sprite_pos(hr_vw2, hr_vh2,
                                                       hr_ox2 + 0x54, hr_oy2 + 4,
                                                       nect_w, nect_h);
                    }
                    guimo_hal_hires_set_overlay_vga(0.0f, 0, 0);
                    guimo_hal_hires_set_overlay_overscan(!hires_font2);
                }
                for (int wi = 0; wi < wait_frames; wi++) {
                    if (wi > 0 && !guimo_hal_overscan_begin_menu_frame(&ov_buf, &ov_w, &ov_h))
                        break;
                    int slot = end_prepare_buf(prev2, ov_buf, ov_w, ov_h);
                    int32_t ox = (ov_w - 320) / 2;
                    int32_t oy = (ov_h - 200) / 2;
                    int32_t bx0 = ov_w, by0 = ov_h, bx1 = 0, by1 = 0;
                    if (!hires_nect) {
                        blit_end_spr_ov(ov_buf, ov_w, ov_h, (const uint8_t *)spr1, ox + 0x54, oy + 4, 0);
                        end_union_box(&bx0, &by0, &bx1, &by1, (const uint8_t *)spr1, ox + 0x54, oy + 4);
                    }
                    if (hires_font2)
                        guimo_hal_hires_text_begin(ov_w, ov_h);
                    ybase = height;
                    next = 0;
                    if (final_txt[0] != '_') {
                        do {
                            end = next;
                            start = end;
                            w = 0;
                            while (final_txt[end] != '\n' && final_txt[end] != '\r' && final_txt[end] != 0) {
                                w += GW(final_txt[end]) + 1;
                                end++;
                            }
                            xpos = (ov_w - w) / 2;
                            for (i = start; i < end; i++) {
                                const uint8_t *gl = (const uint8_t *)GLYPH(final_txt[i]);
                                if (hires_font2) {
                                    guimo_hal_hires_text_glyph((uint8_t)final_txt[i], xpos, ybase, (int32_t)GW(final_txt[i]), 28);
                                } else {
                                    blit_end_spr_ov(ov_buf, ov_w, ov_h, gl, xpos, ybase, 0);
                                    end_union_box(&bx0, &by0, &bx1, &by1, gl, xpos, ybase);
                                }
                                xpos += GW(final_txt[i]) + 1;
                            }
                            if (start != end)
                                ybase += 0x1e;
                            next = end + 1;
                        } while (final_txt[next] != '_');
                    }
                    end_finish_dirty(&prev2[slot], ov_w, ov_h, bx0, by0, bx1, by1);
                    g_41d0(p + 4);
                }
                height--;
                remain = height - ybase;
            } else {
                bool hires_font2 = guimo_hal_hires_font_available();
                if (hires_nect) {
                    if (hr_vw2 != 320 || hr_vh2 != 200) {
                        hr_vw2 = 320;
                        hr_vh2 = 200;
                        hr_ox2 = 0;
                        hr_oy2 = 0;
                        guimo_hal_hires_set_sprite_pos(320, 200, 0x54, 4, nect_w, nect_h);
                    }
                    guimo_hal_hires_set_overlay_overscan(false);
                    guimo_hal_hires_set_overlay_vga(hires_font2 ? 0.0f : 1.0f, 0, 0);
                }
                g_3890(p + 4, 0);
                if (!hires_nect)
                    g_42a0(p + 4, spr1, 0x54, 4, 0, 0);
                for (int wi = 0; wi < wait_frames; wi++) {
                    if (hires_font2)
                        guimo_hal_hires_text_begin(320, 200);
                    ybase = height;
                    next = 0;
                    if (final_txt[0] != '_') {
                        do {
                            end = next;
                            start = end;
                            w = 0;
                            while (final_txt[end] != '\n' && final_txt[end] != '\r' && final_txt[end] != 0) {
                                w += GW(final_txt[end]) + 1;
                                end++;
                            }
                            xpos = (0x140 - w) / 2;
                            for (i = start; i < end; i++) {
                                if (hires_font2) {
                                    guimo_hal_hires_text_glyph((uint8_t)final_txt[i], xpos, ybase, (int32_t)GW(final_txt[i]), 28);
                                } else if (wi == 0) {
                                    g_42a0(p + 4, GLYPH(final_txt[i]), xpos, ybase, 0, 0);
                                }
                                xpos += GW(final_txt[i]) + 1;
                            }
                            if (start != end)
                                ybase += 0x1e;
                            next = end + 1;
                        } while (final_txt[next] != '_');
                    }
                    g_41d0(p + 4);
                }
                height--;
                remain = height - ybase;
            }
            if (first == 1) {
                int total = (frames * 70) / 15;
                wait_frames = total / ybase;
                if (wait_frames <= 0)
                    wait_frames = 1;
                g_4630(p + 4, 1);
                first = 0;
            }
        } while (height > remain);
    }

    while (g_65448() <= 0x19258) {
        if (!guimo_hal_poll_events())
            break;
        guimo_hal_delay_ms(1);
    }

    g_4550(p + 4, 1);
    if (hires_nect)
        guimo_hal_hires_end_screen();
    g_5dab0(p + 0x4e8c);
    g_5d9b0(p + 0x4e8c);
    g_5d950(p + 0x4e8c, (const char *)g_5b8d0);

    for (i = 0; i <= 3; i++) {
        int cnt;
        ang[i] = 0;
        dang[i] = RND(10) + 1;
        amp[i] = RND(c0c << 7);
        dy[i] = RND(0x60) + 0x40;
        x[i] = cb7 << 7;
        y[i] = c4b << 7;
        c[i] = 0;
        dc[i] = RND(12) + 0x18;
        cnt = dc[i] >> 7;
        if (cnt != 0) {
            int dv = 16 / cnt;
            cnt = RND(dv);
        }
        for (j = 0; j < cnt; j++) {
            c[i] += dc[i];
            if (c[i] > 0x7ff) {
                ang[i] = 0;
                dang[i] = RND(10) + 1;
                amp[i] = RND(c0c << 7);
                dy[i] = RND(0x60) + 0x40;
                x[i] = cb7 << 7;
                y[i] = c4b << 7;
                c[i] = 0;
                dc[i] = RND(12) + 0x18;
                break;
            } else {
                ang[i] += dang[i];
                if (ang[i] > 0x167)
                    ang[i] -= 0x168;
                x[i] = (int)(g_73dec[ang[i]] * amp[i]) + (cb7 << 7);
                y[i] -= dy[i];
            }
        }
    }

    g_65438();
    g_5d990(p + 0x4e8c);
    g_5d9e0(p + 0x4e8c, 100);
    g_5dbc0(p + 0x4e8c, 100);
    g_3890(p + 4, 0);
    g_41d0(p + 4);
    g_3a10(p + 4, p + 0x5cc4);
    g_4770(p + 4);

    const uint8_t *guimo_spr = (const uint8_t *)(*(void **)(p + 0x5c80));
    int32_t guimo_w = guimo_spr ? (int32_t)(*(const uint16_t *)guimo_spr) : 115;
    int32_t guimo_h = guimo_spr ? (int32_t)guimo_spr[2] : 192;
    int32_t hr_vw3 = 320, hr_vh3 = 200;
    guimo_hal_hires_get_sprite_canvas(&hr_vw3, &hr_vh3);
    int32_t hr_ox3 = (hr_vw3 - 320) / 2;
    int32_t hr_oy3 = (hr_vh3 - 200) / 2;
    bool hires_guimo = guimo_hal_hires_begin_sprite("intro", hr_vw3, hr_vh3,
                                                    hr_ox3 + 0x53, hr_oy3 + 5,
                                                    guimo_w, guimo_h);
    if (hires_guimo)
        guimo_hal_hires_set_fade(0.0f);

    wait_frames = 1;
    first = 1;
    height = 0xc8;
    {
        EndPrevRect prev3[3];
        memset(prev3, 0, sizeof(prev3));
        int ov_inited3 = 0;
        int32_t ov_prev_h3 = 0;
        do {
            uint8_t *ov_buf = 0;
            int32_t ov_w = 0, ov_h = 0;
            if (guimo_hal_overscan_begin_menu_frame(&ov_buf, &ov_w, &ov_h)) {
                if (!ov_inited3) {
                    height = ov_h;
                    ov_prev_h3 = ov_h;
                    ov_inited3 = 1;
                } else if (ov_h != ov_prev_h3) {
                    height += (ov_h - ov_prev_h3) / 2;
                    ov_prev_h3 = ov_h;
                }
                const uint8_t *base_spr = (const uint8_t *)(*(void **)(p + 0x5c80));
                const uint8_t *remap_tbl = *(const uint8_t *const *)(p + 4 + 0x610);
                int32_t puff_x[4], puff_y[4];
                const uint8_t *puff_spr[4];
                for (i = 0; i <= 3; i++) {
                    puff_spr[i] = (const uint8_t *)(*(void **)(p + 0x5c84 + (c[i] >> 7) * 4));
                    puff_x[i] = x[i] >> 7;
                    puff_y[i] = y[i] >> 7;
                    c[i] += dc[i];
                    if (c[i] > 0x7ff) {
                        ang[i] = 0;
                        dang[i] = RND(10) + 1;
                        amp[i] = RND(c0c << 7);
                        dy[i] = RND(0x60) + 0x40;
                        x[i] = cb7 << 7;
                        y[i] = c4b << 7;
                        c[i] = 0;
                        dc[i] = RND(12) + 0x18;
                    } else {
                        ang[i] += dang[i];
                        if (ang[i] > 0x167)
                            ang[i] -= 0x168;
                        x[i] = (cb7 << 7) + (int)(g_73dec[ang[i]] * amp[i]);
                        y[i] -= dy[i];
                    }
                }
                bool hires_font3 = guimo_hal_hires_font_available();
                if (hires_guimo) {
                    if (ov_w != hr_vw3 || ov_h != hr_vh3) {
                        hr_vw3 = ov_w;
                        hr_vh3 = ov_h;
                        hr_ox3 = (hr_vw3 - 320) / 2;
                        hr_oy3 = (hr_vh3 - 200) / 2;
                        guimo_hal_hires_set_sprite_pos(hr_vw3, hr_vh3,
                                                       hr_ox3 + 0x53, hr_oy3 + 5,
                                                       guimo_w, guimo_h);
                    }
                    guimo_hal_hires_set_overlay_vga_screen(1.0f, hr_ox3, hr_oy3 - 25);
                    guimo_hal_hires_set_overlay_overscan(!hires_font3);
                    g_3890(p + 4, 0);
                    for (i = 0; i <= 3; i++)
                        g_42a0(p + 4, (void *)puff_spr[i], puff_x[i], puff_y[i] + 32, 0, 1);
                }
                for (int wi = 0; wi < wait_frames; wi++) {
                    if (wi > 0 && !guimo_hal_overscan_begin_menu_frame(&ov_buf, &ov_w, &ov_h))
                        break;
                    int slot = end_prepare_buf(prev3, ov_buf, ov_w, ov_h);
                    int32_t ox = (ov_w - 320) / 2;
                    int32_t oy = (ov_h - 200) / 2;
                    int32_t bx0 = ov_w, by0 = ov_h, bx1 = 0, by1 = 0;
                    if (!hires_guimo) {
                        blit_end_spr_ov(ov_buf, ov_w, ov_h, base_spr, ox + 0x53, oy + 5, 0);
                        end_union_box(&bx0, &by0, &bx1, &by1, base_spr, ox + 0x53, oy + 5);
                        for (i = 0; i <= 3; i++) {
                            blit_end_spr_ov(ov_buf, ov_w, ov_h, puff_spr[i], ox + puff_x[i], oy + puff_y[i], remap_tbl);
                            end_union_box(&bx0, &by0, &bx1, &by1, puff_spr[i], ox + puff_x[i], oy + puff_y[i]);
                        }
                    }
                    if (hires_font3)
                        guimo_hal_hires_text_begin(ov_w, ov_h);
                    ybase = height;
                    next = 0;
                    if (credits_txt[0] != '_') {
                        do {
                            end = next;
                            start = end;
                            w = 0;
                            while (credits_txt[end] != '\n' && credits_txt[end] != '\r' && credits_txt[end] != 0) {
                                w += GW(credits_txt[end]) + 1;
                                end++;
                            }
                            xpos = (ov_w - w) / 2;
                            for (i = start; i < end; i++) {
                                const uint8_t *gl = (const uint8_t *)GLYPH(credits_txt[i]);
                                if (hires_font3) {
                                    guimo_hal_hires_text_glyph((uint8_t)credits_txt[i], xpos, ybase, (int32_t)GW(credits_txt[i]), 28);
                                } else {
                                    blit_end_spr_ov(ov_buf, ov_w, ov_h, gl, xpos, ybase, 0);
                                    end_union_box(&bx0, &by0, &bx1, &by1, gl, xpos, ybase);
                                }
                                xpos += GW(credits_txt[i]) + 1;
                            }
                            if (start != end)
                                ybase += 0x1e;
                            next = end + 1;
                        } while (credits_txt[next] != '_');
                    }
                    end_finish_dirty(&prev3[slot], ov_w, ov_h, bx0, by0, bx1, by1);
                    g_41d0(p + 4);
                }
                height--;
                remain = height - ybase;
            } else {
                bool hires_font3 = guimo_hal_hires_font_available();
                if (hires_guimo) {
                    if (hr_vw3 != 320 || hr_vh3 != 200) {
                        hr_vw3 = 320;
                        hr_vh3 = 200;
                        hr_ox3 = 0;
                        hr_oy3 = 0;
                        guimo_hal_hires_set_sprite_pos(320, 200, 0x53, 5, guimo_w, guimo_h);
                    }
                    guimo_hal_hires_set_overlay_overscan(false);
                    guimo_hal_hires_set_overlay_vga_screen(1.0f, 0, 0);
                }
                g_3890(p + 4, 0);
                if (!hires_guimo)
                    g_42a0(p + 4, *(void **)(p + 0x5c80), 0x53, 5, 0, 0);
                for (i = 0; i <= 3; i++) {
                    g_42a0(p + 4, *(void **)(p + 0x5c84 + (c[i] >> 7) * 4),
                           x[i] >> 7, (y[i] >> 7) + (hires_guimo ? 7 : 0), 0, 1);
                    c[i] += dc[i];
                    if (c[i] > 0x7ff) {
                        ang[i] = 0;
                        dang[i] = RND(10) + 1;
                        amp[i] = RND(c0c << 7);
                        dy[i] = RND(0x60) + 0x40;
                        x[i] = cb7 << 7;
                        y[i] = c4b << 7;
                        c[i] = 0;
                        dc[i] = RND(12) + 0x18;
                    } else {
                        ang[i] += dang[i];
                        if (ang[i] > 0x167)
                            ang[i] -= 0x168;
                        x[i] = (cb7 << 7) + (int)(g_73dec[ang[i]] * amp[i]);
                        y[i] -= dy[i];
                    }
                }
                for (int wi = 0; wi < wait_frames; wi++) {
                    if (hires_font3)
                        guimo_hal_hires_text_begin(320, 200);
                    ybase = height;
                    next = 0;
                    if (credits_txt[0] != '_') {
                        do {
                            end = next;
                            start = end;
                            w = 0;
                            while (credits_txt[end] != '\n' && credits_txt[end] != '\r' && credits_txt[end] != 0) {
                                w += GW(credits_txt[end]) + 1;
                                end++;
                            }
                            xpos = (0x140 - w) / 2;
                            for (i = start; i < end; i++) {
                                if (hires_font3) {
                                    guimo_hal_hires_text_glyph((uint8_t)credits_txt[i], xpos, ybase, (int32_t)GW(credits_txt[i]), 28);
                                } else if (wi == 0) {
                                    g_42a0(p + 4, GLYPH(credits_txt[i]), xpos, ybase, 0, 0);
                                }
                                xpos += GW(credits_txt[i]) + 1;
                            }
                            if (start != end)
                                ybase += 0x1e;
                            next = end + 1;
                        } while (credits_txt[next] != '_');
                    }
                    g_41d0(p + 4);
                }
                height--;
                remain = height - ybase;
            }
            if (first == 1) {
                wait_frames = (frames * 8) / ybase;
                if (wait_frames <= 0)
                    wait_frames = 1;
                g_4630(p + 4, 1);
                first = 0;
            }
        } while (height > remain);
    }

    g_3b10(p + 4);
    if (hires_guimo)
        guimo_hal_hires_set_grayscale(true);
    g_5dc70(p + 0x4e8c, sfx, 0, 100);

    while (g_65448() <= 0x3d090) {
        if (!guimo_hal_poll_events())
            break;
        if (*(int *)(p + 0x4e6c) == 1)
            g_65e80(1, &h1, &h2, &h3, &h4, &h5, &h6);
        if (g_85135 == 1)
            break;
        guimo_hal_delay_ms(1);
    }

    g_4550(p + 4, 1);
    if (hires_guimo)
        guimo_hal_hires_end_screen();
    g_5dab0(p + 0x4e8c);
    g_5d9b0(p + 0x4e8c);
    g_3890(p + 4, 0);
    g_41d0(p + 4);
    g_4220(p + 4);

    if (*(void **)(p + 0x5c80)) {
        g_6679c(*(void **)(p + 0x5c80));
        *(void **)(p + 0x5c80) = 0;
    }
    for (i = 0; i <= 0xf; i++) {
        if (((void **)(p + 0x5c84))[i]) {
            g_6679c(((void **)(p + 0x5c84))[i]);
            ((void **)(p + 0x5c84))[i] = 0;
        }
    }
    for (i = 0; i <= 0xff; i++) {
        if (((void **)(p + 0x5808))[i]) {
            g_6679c(((void **)(p + 0x5808))[i]);
            ((void **)(p + 0x5808))[i] = 0;
        }
    }

    g_5de40(p + 0x4e8c);
    if (sfx != -1)
        g_5ddd0(p + 0x4e8c, sfx);
    g_4b40(p + 4);
    g_6679c(spr0);
    g_6679c(spr1);
    g_6679c(final_txt);
    g_6679c(credits_txt);
}

void f_5c8fc(char *p)
{
    g_9234(p + 0x4e6c);
    g_65368();
    g_3930(p + 4);
    g_68590();
    g_6939c("Out of memory! Please, read your user's manual...\n");
    g_693c4(1);
}

void *f_5c93c(char *s, void *a1, void *a2, void *a3)
{
    *(short *)(s + 0x14) = 10;
    *(short *)(s + 0x16) = 6;
    *(int *)(s + 0x08) = 8;
    *(int *)(s + 0x0c) = 6;
    *(int *)(s + 0x10) = 2;
    *(int *)(s + 0x18) = 0;
    *(int *)(s + 0x194) = 0;
    *(void **)(s + 0x1a0) = a1;
    *(void **)(s + 0x19c) = a2;
    *(void **)(s + 0x198) = a3;
    return s;
}

void f_5c99c(void)
{
}

void f_5c9ac(char *s, int x, int y, int w, int h, int col)
{
    if (*(int *)(s + 0x18) <= 10)
        col = 0;
    else if (*(int *)(s + 0x18) == 20)
        *(int *)(s + 0x18) = 0;
    (*(int *)(s + 0x18))++;
    g_3d60(*(void **)(s + 0x19c),
           x << 4, y << 4,
           ((x + w) << 4) - 1, ((y + h) << 4) - 1,
           col);
}

void f_5ca1c(void)
{
}

int f_5ca2c(char *s, const char *name)
{
    char buf[0x30];
    char *m;

    g_67bfc(buf, "%s.MAT", name);
    m = *(char **)(s + 0x19c);
    if (g_2e30(*(void **)(s + 0x1a0), buf, *(void **)(m + 0x3eb0), 0, 0,
               (*(unsigned short *)(m + 0x628) * *(unsigned short *)(m + 0x62a)) * 4) != 1)
        return 5;
    if (g_1570(*(void **)(s + 0x1a0), g_74d2c, buf) != 1)
        return 5;
    return 1;
}

void f_5cadc(void)
{
}

}
