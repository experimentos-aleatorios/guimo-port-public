/* m32 override for src/g61/g61blit.c
 * Preserves exact 320x192 behavior in normal mode, and anchors the sliding
 * notification banner (e.g. "Energy!", "Slowing down...", "Detail: High") to
 * the top-right edge of the expanded viewport in --overscan mode.
 */
#include <string.h>

extern int g_652c(void *surface, void *glyph, int x, int y, int clip_x, int clip_y);
extern int guimo_hal_overscan_get_target(unsigned char **out_buf, int *out_w, int *out_h,
                                         int *out_x0, int *out_y0);
extern int guimo_hal_hires_font_available(void);
extern void guimo_hal_hires_text_glyph(unsigned char ch, int x, int y, int orig_w, int orig_h);
extern int guimo_interp_draw_only;

struct font_glyph {
    unsigned short width;               /* +0x00: glyph pixel width */
};

struct hud_banner_ctx {
    char pad0[0x1dd18];
    struct font_glyph *glyph_table[256];/* +0x1dd18: 256-entry bitmap font table */
    char pad1[0x1e11d - 0x1e118];
    unsigned char font_height;          /* +0x1e11d: line height in pixels */
    char pad2[0x1f678 - 0x1e11e];
    char banner_text[0x100];            /* +0x1f678: NUL-terminated banner text */
    int banner_timer;                   /* +0x1f778: frames remaining before retract */
    int pad3;
    int banner_x;                       /* +0x1f780: banner X offset (= 320 - text_w) */
    int banner_y;                       /* +0x1f784: banner Y slide position */
    char pad4[0x1f7a0 - 0x1f788];
    char render_surface[0x1fe08 - 0x1f7a0]; /* +0x1f7a0: destination surface */
    short origin_x;                     /* +0x1fe08: viewport X origin */
    short origin_y;                     /* +0x1fe0a: viewport Y origin */
};

void t_4bed0(struct hud_banner_ctx *hud, int draw)
{
    int x;
    int y;
    unsigned int i;

    if (draw == 1 && hud->banner_y > -(int)hud->font_height) {
        unsigned char *ov_buf = 0;
        int ov_w = 0, ov_h = 0, ov_x0 = 0, ov_y0 = 0;
        int use_ov = guimo_hal_overscan_get_target(&ov_buf, &ov_w, &ov_h, &ov_x0, &ov_y0);
        int use_hr = guimo_hal_hires_font_available();
        int ox = use_ov ? ov_x0 : (int)hud->origin_x;
        int oy = use_ov ? ov_y0 : (int)hud->origin_y;
        if (use_ov) {
            /* Uniform 16px top-right corner margin in --overscan:
             *   - X: hud->banner_x = 320 - text_width -> right edge at ov_w - 16
             *   - Y: map banner_y from [-fh .. 4] -> [-fh .. 16] so it enters cleanly
             *        from above the screen and settles 16px from the top edge. */
            int fh = (int)hud->font_height;
            int mapped_y = -fh + ((hud->banner_y + fh) * (16 + fh) + (4 + fh) / 2) / (4 + fh);
            x = ov_x0 + (ov_w - 320) + hud->banner_x - 16;
            y = ov_y0 + mapped_y;
        } else {
            x = hud->origin_x + hud->banner_x;
            y = hud->origin_y + hud->banner_y;
        }
        for (i = 0; i < strlen(hud->banner_text); i++) {
            if (use_hr) {
                guimo_hal_hires_text_glyph((unsigned char)hud->banner_text[i],
                                           x - ox, (y - oy) + (use_ov ? 0 : 4),
                                           (int)hud->glyph_table[(signed char)hud->banner_text[i]]->width,
                                           28);
            } else {
                g_652c(hud->render_surface,
                       hud->glyph_table[(signed char)hud->banner_text[i]],
                       x, y, 0, 0);
            }
            x += 1 + hud->glyph_table[(signed char)hud->banner_text[i]]->width;
        }
    }
    if (guimo_interp_draw_only)
        return;
    if (hud->banner_timer > 0) {
        if (hud->banner_y <= 3)
            hud->banner_y += 2;
    } else {
        if (hud->banner_y > -(int)hud->font_height)
            hud->banner_y -= 2;
    }
    hud->banner_timer--;
}
