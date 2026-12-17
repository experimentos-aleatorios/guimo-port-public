/* m32 override for src/g61/g61_522bc.c
 * Preserves exact 32-bit ILP32 offsets from ../guimo-decomp-5th/src/g61/g61_522bc.c;
 * pumps guimo_hal_poll_events() + guimo_hal_delay_ms(1) in the key-release
 * spin loop so scripted/synthetic inputs release cleanly under Linux HAL.
 * In --overscan mode, renders the Guimo title scroll at full overscan
 * resolution starting below the bottom edge of the overscan viewport while
 * preserving the original upward velocity cap (6 px/frame) and easing curve.
 */
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

struct title_ctx {
    unsigned char pad_0000[0x0004];
    unsigned char screen[0x4e68];
    int joy_enabled;
    unsigned char pad_4e70[0x0db0];
    int anim_sprites[11];
    int logo_sprite;
    unsigned char pad_5c50[0x0674];
    unsigned char palette[1];
};

extern void *g_3a10(void *, void *);
extern void *g_9734(void *);
extern void *g_3890(void *, int);
extern void *g_42a0(void *, int, int, int, int, int);
extern void *g_41d0(void *);
extern void *g_4550(void *, int);
extern void *g_65e80(int, ...);
extern void guimo_hal_poll_events(void);
extern void guimo_hal_delay_ms(unsigned int ms);
extern bool guimo_hal_overscan_begin_menu_frame(uint8_t **out_buf, int32_t *out_w, int32_t *out_h);
extern void guimo_hal_overscan_set_dirty_rect(int32_t x, int32_t y, int32_t w, int32_t h);
extern bool guimo_hal_hires_begin_sprite(const char *asset_name,
                                         int32_t virt_w, int32_t virt_h,
                                         int32_t spr_x, int32_t spr_y,
                                         int32_t spr_w, int32_t spr_h);
extern void guimo_hal_hires_set_sprite_pos(int32_t virt_w, int32_t virt_h,
                                           int32_t spr_x, int32_t spr_y,
                                           int32_t spr_w, int32_t spr_h);
extern void guimo_hal_hires_get_sprite_canvas(int32_t *out_virt_w, int32_t *out_virt_h);
extern void guimo_hal_hires_end_screen(void);

typedef struct TitlePrevRect {
    uint8_t *buf;
    int32_t  ov_w;
    int32_t  ov_h;
    int32_t  x0;
    int32_t  y0;
    int32_t  x1;
    int32_t  y1;
} TitlePrevRect;

static void clear_rect_ov(uint8_t *buf, int32_t ov_w, int32_t ov_h,
                          int32_t x0, int32_t y0, int32_t x1, int32_t y1)
{
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > ov_w) x1 = ov_w;
    if (y1 > ov_h) y1 = ov_h;
    if (x0 >= x1 || y0 >= y1)
        return;
    size_t span = (size_t)(x1 - x0);
    for (int32_t r = y0; r < y1; r++)
        memset(buf + (size_t)r * (size_t)ov_w + (size_t)x0, 0, span);
}

extern unsigned char g_8516d;
extern unsigned char g_85150;
extern unsigned char g_85135;

static void blit_spr_ov(uint8_t *dst_buf, int32_t dst_w, int32_t dst_h,
                        const uint8_t *spr, int32_t x, int32_t y)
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

#define POLL_CONFIRM(ctx) \
    ((ctx)->joy_enabled == 1 \
        ? (g_65e80(1, &joy0, &joy1, &joy2, &joy3, &joy_btn, &joy5), \
           (joy_btn == 1 ? 1 : (int)g_8516d)) \
        : (int)g_8516d)

#define POLL_KEY(ctx, key) \
    (((ctx)->joy_enabled == 1 \
        ? (void)g_65e80(1, &joy0, &joy1, &joy2, &joy3, &joy_btn, &joy5) \
        : (void)0), \
     (key))

int t_522bc(struct title_ctx *ctx, char *unused)
{
    int anim_tick;
    int done;
    int frame_count;
    int cancelled;
    unsigned char skip_pressed;
    unsigned char key_held;
    int joy0, joy1, joy2, joy3, joy_btn, joy5;
    int logo_y = 0xf0;
    int anim_frame = 0;
    int confirm_key;
    int ov_inited = 0;
    double ov_start_d = 0.0;
    double ov_dur = 1.0;
    int ov_t = 0;
    TitlePrevRect prev[3];
    memset(prev, 0, sizeof(prev));

    anim_tick = 0;
    done = 0;
    frame_count = 0;
    cancelled = 0;

    g_3a10(ctx->screen, ctx->palette);
    g_9734(&ctx->joy_enabled);

    static const char *const k_guimotit_names[11] = {
        "guimotit_0", "guimotit_1", "guimotit_2", "guimotit_3",
        "guimotit_4", "guimotit_5", "guimotit_6", "guimotit_7",
        "guimotit_8", "guimotit_9", "guimotit_10"
    };
    int32_t hr_vw = 320, hr_vh = 200;
    guimo_hal_hires_get_sprite_canvas(&hr_vw, &hr_vh);
    int32_t hr_ox = (hr_vw - 320) / 2;
    int32_t hr_oy = (hr_vh - 200) / 2;
    int32_t hr_init_y = (hr_vw > 320 || hr_vh > 200) ? (hr_vh + 0x28) : logo_y;
    bool hires_active = guimo_hal_hires_begin_sprite(k_guimotit_names[0], hr_vw, hr_vh,
                                                     hr_ox + 0x0c, hr_init_y - 0x24,
                                                     301, 116);
    int hires_shown_frame = 0;
    if (hires_active)
        g_3890(ctx->screen, 0);

    for (;;) {
        uint8_t *ov_buf = 0;
        int32_t ov_w = 0, ov_h = 0;
        if (hires_active) {
            int32_t cur_vw = 320, cur_vh = 200;
            guimo_hal_hires_get_sprite_canvas(&cur_vw, &cur_vh);
            hr_vw = cur_vw;
            hr_vh = cur_vh;
            hr_ox = (hr_vw - 320) / 2;
            hr_oy = (hr_vh - 200) / 2;

            int32_t draw_y;
            if (hr_vw > 320 || hr_vh > 200) {
                int32_t target_y = hr_oy + 0x32;
                if (!ov_inited) {
                    int32_t start_y = hr_vh + 0x28;
                    int32_t dist = start_y - target_y;
                    if (dist < (0xf0 - 0x32))
                        dist = 0xf0 - 0x32;
                    ov_start_d = (double)dist;
                    ov_dur = (3.0 * ov_start_d) / 6.0;
                    ov_t = 0;
                    ov_inited = 1;
                }
                double rel_y = 0.0;
                if ((double)ov_t < ov_dur) {
                    double rem = 1.0 - ((double)ov_t / ov_dur);
                    rel_y = ov_start_d * rem * rem * rem;
                }
                draw_y = target_y + (int32_t)(rel_y + 0.5);
                if ((double)ov_t < ov_dur)
                    ov_t++;
            } else {
                draw_y = logo_y;
                if (logo_y > 0x32) {
                    int step = (logo_y - 0x32) / 0x1c;
                    if (step > 0)
                        logo_y -= step;
                    else
                        logo_y--;
                }
            }

            if (anim_frame != hires_shown_frame) {
                guimo_hal_hires_begin_sprite(k_guimotit_names[anim_frame], hr_vw, hr_vh,
                                             hr_ox + 0x0c, draw_y - 0x24, 301, 116);
                hires_shown_frame = anim_frame;
            } else {
                guimo_hal_hires_set_sprite_pos(hr_vw, hr_vh,
                                               hr_ox + 0x0c, draw_y - 0x24, 301, 116);
            }
            g_41d0(ctx->screen);
        } else if (guimo_hal_overscan_begin_menu_frame(&ov_buf, &ov_w, &ov_h)) {
            int32_t ox = (ov_w - 320) / 2;
            int32_t oy = (ov_h - 200) / 2;
            int32_t target_y = oy + 0x32;
            if (!ov_inited) {
                /* Start 4px below the overscan bottom edge (matching 0xf0 - 0x24 = 204
                 * on 320x200) so the spinning emblem emerges cleanly from off-screen.
                 * Cubic ease-out y(t) = D * (1 - t/T)^3 with T = 3*D / 6.0 starts at
                 * the original 6 px/frame upward speed and brakes smoothly all the way
                 * into target_y with zero plateau or abrupt stop. */
                int32_t start_y = ov_h + 0x28;
                int32_t dist = start_y - target_y;
                if (dist < (0xf0 - 0x32))
                    dist = 0xf0 - 0x32;
                ov_start_d = (double)dist;
                ov_dur = (3.0 * ov_start_d) / 6.0;
                ov_t = 0;
                ov_inited = 1;
            }
            double rel_y = 0.0;
            if ((double)ov_t < ov_dur) {
                double rem = 1.0 - ((double)ov_t / ov_dur);
                rel_y = ov_start_d * rem * rem * rem;
            }
            int32_t draw_y = target_y + (int32_t)(rel_y + 0.5);

            /* Clear only the previously drawn logo rect on each rotating overscan buffer
             * (~35 KB vs 1.05 MB at 1366x768) after an initial full-buffer clear. */
            int slot = -1;
            for (int k = 0; k < 3; k++) {
                if (prev[k].buf == ov_buf) {
                    slot = k;
                    break;
                }
            }
            if (slot >= 0 && prev[slot].ov_w == ov_w && prev[slot].ov_h == ov_h) {
                clear_rect_ov(ov_buf, ov_w, ov_h,
                              prev[slot].x0, prev[slot].y0,
                              prev[slot].x1, prev[slot].y1);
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

            const uint8_t *logo_spr = (const uint8_t *)(uintptr_t)ctx->logo_sprite;
            const uint8_t *spin_spr = (const uint8_t *)(uintptr_t)ctx->anim_sprites[anim_frame];
            int32_t logo_x = ox + 0x0c;
            int32_t spin_x = ox + 0x7d;
            int32_t spin_y = draw_y - 0x24;
            blit_spr_ov(ov_buf, ov_w, ov_h, logo_spr, logo_x, draw_y);
            blit_spr_ov(ov_buf, ov_w, ov_h, spin_spr, spin_x, spin_y);

            /* Compute tight clipped bounding box for partial CPU clear & GL sub-upload. */
            int32_t lw = logo_spr ? (int32_t)(*(const uint16_t *)logo_spr) : 0;
            int32_t lh = logo_spr ? (int32_t)logo_spr[2] : 0;
            int32_t sw = spin_spr ? (int32_t)(*(const uint16_t *)spin_spr) : 0;
            int32_t sh = spin_spr ? (int32_t)spin_spr[2] : 0;
            int32_t bx0 = (logo_x < spin_x) ? logo_x : spin_x;
            int32_t by0 = (draw_y < spin_y) ? draw_y : spin_y;
            int32_t bx1 = (logo_x + lw > spin_x + sw) ? (logo_x + lw) : (spin_x + sw);
            int32_t by1 = (draw_y + lh > spin_y + sh) ? (draw_y + lh) : (spin_y + sh);
            if (bx0 < 0) bx0 = 0;
            if (by0 < 0) by0 = 0;
            if (bx1 > ov_w) bx1 = ov_w;
            if (by1 > ov_h) by1 = ov_h;
            if (bx0 >= bx1 || by0 >= by1) {
                prev[slot].x0 = prev[slot].y0 = prev[slot].x1 = prev[slot].y1 = 0;
                guimo_hal_overscan_set_dirty_rect(0, 0, 0, 0);
            } else {
                prev[slot].x0 = bx0;
                prev[slot].y0 = by0;
                prev[slot].x1 = bx1;
                prev[slot].y1 = by1;
                guimo_hal_overscan_set_dirty_rect(bx0, by0, bx1 - bx0, by1 - by0);
            }

            g_41d0(ctx->screen);

            if ((double)ov_t < ov_dur)
                ov_t++;
        } else {
            g_3890(ctx->screen, 0);
            g_42a0(ctx->screen, ctx->logo_sprite, 0xc, logo_y, 0, 0);
            g_42a0(ctx->screen, ctx->anim_sprites[anim_frame], 0x7d, logo_y - 0x24,
                   0, 0);
            g_41d0(ctx->screen);

            if (logo_y > 0x32) {
                int step = (logo_y - 0x32) / 0x1c;
                if (step > 0)
                    logo_y -= step;
                else
                    logo_y--;
            }
        }

        if (anim_tick == 4) {
            anim_tick = 0;
            anim_frame++;
            if (anim_frame > 0xa)
                anim_frame = 0;
        } else {
            anim_tick++;
        }

        skip_pressed = 0;
        confirm_key = POLL_CONFIRM(ctx);
        if (confirm_key == 1 || POLL_KEY(ctx, g_85150) == 1)
            skip_pressed = 1;
        if (skip_pressed)
            done = 1;
        if (POLL_KEY(ctx, g_85135) == 1) {
            done = 1;
            cancelled = 1;
        }
        if (frame_count > 0x3e8)
            break;
        frame_count++;
        if (done == 0)
            continue;
        break;
    }

    do {
        guimo_hal_poll_events();
        key_held = 0;
        confirm_key = POLL_CONFIRM(ctx);
        if (confirm_key == 1 ||
            POLL_KEY(ctx, g_85150) == 1 ||
            POLL_KEY(ctx, g_85135) == 1) {
            key_held = 1;
            guimo_hal_delay_ms(1);
        }
    } while (key_held);

    g_4550(ctx->screen, 1);
    if (hires_active)
        guimo_hal_hires_end_screen();
    g_3890(ctx->screen, 0);
    g_41d0(ctx->screen);
    g_9734(&ctx->joy_enabled);
    return cancelled;
}
