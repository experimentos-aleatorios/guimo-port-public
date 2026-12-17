#include <stdint.h>
#include <string.h>

extern "C" {
extern int g_8512c;
extern int g_7512c[];
extern const double g_73dec[];
extern unsigned char g_8516d;
extern unsigned char g_85150;
extern unsigned char g_85135;

extern void g_3890(void *, int);
extern void g_3a10(void *, void *);
extern int g_41d0(void *);
extern void g_42a0(void *, int, int, int, int, int);
extern void g_4550(void *, int);
extern void g_4630(void *, int);
extern void g_4770(void *);
extern void g_65e80(int, void *, void *, void *, void *, void *, int *);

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
extern void guimo_hal_hires_set_overlay_vga_screen(float gain, int32_t vga_x, int32_t vga_y);
extern void guimo_hal_hires_end_screen(void);
extern void guimo_hal_hires_set_fade(float brightness);

#define rnd(d) ((g_8512c <= 0x3fff) ? (g_7512c[g_8512c++] % (d)) : (g_8512c = 0, g_7512c[0] % (d)))

struct IntroPrevRect {
	uint8_t *buf;
	int32_t ov_w, ov_h;
	int32_t x0, y0, x1, y1;
};

static void blit_intro_spr_ov(uint8_t *dst_buf, int32_t dst_w, int32_t dst_h,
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

static void union_spr_box(int32_t *bx0, int32_t *by0, int32_t *bx1, int32_t *by1,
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

int t_516fc(unsigned char *b60)
{
	int x[4], y[4], amp[4], dy[4], ang[4], dang[4], c[4], dc[4];
	int i, j;
	int d10 = 10;
	int c4b = 0x4b;
	int c0c = 0xc;
	int quit = 0;
	int redraw = 1;
	int life = 0x190;
	int hit = 0;
	int cnt;
	int r600;
	int cb7 = 0xb7;
	IntroPrevRect prev[3];
	memset(prev, 0, sizeof(prev));

	i = 0;
	r600 = 0x600;
	for (; i <= 3; i++) {
		ang[i] = 0;
		dang[i] = rnd(d10) + 1;
		amp[i] = rnd(r600);
		dy[i] = rnd(0x60) + 0x40;
		x[i] = 0x5b80;
		y[i] = c4b << 7;
		c[i] = 0;
		dc[i] = rnd(12) + 0x18;
		cnt = dc[i] >> 7;
		if (cnt != 0) {
			int dv = 16 / cnt;
			cnt = rnd(dv);
		}
		for (j = 0; j < cnt; j++) {
			c[i] += dc[i];
			if (c[i] > 0x7ff) {
				ang[i] = 0;
				dang[i] = rnd(d10) + 1;
				amp[i] = rnd(r600);
				dy[i] = rnd(0x60) + 0x40;
				x[i] = 0x5b80;
				y[i] = c4b << 7;
				c[i] = 0;
				dc[i] = rnd(12) + 0x18;
				break;
			} else {
				ang[i] += dang[i];
				if (ang[i] > 0x167)
					ang[i] -= 0x168;
				x[i] = (int)(g_73dec[ang[i]] * amp[i]) + 0x5b80;
				y[i] -= dy[i];
			}
		}
	}

	g_3a10(b60 + 4, b60 + 0x5cc4);
	g_4770(b60 + 4);
	const uint8_t *intro_base_spr = (const uint8_t *)(uintptr_t)(*(int *)(b60 + 0x5c80));
	int32_t intro_spr_w = intro_base_spr ? (int32_t)(*(const uint16_t *)intro_base_spr) : 115;
	int32_t intro_spr_h = intro_base_spr ? (int32_t)intro_base_spr[2] : 192;
	int32_t hr_vw = 320, hr_vh = 200;
	guimo_hal_hires_get_sprite_canvas(&hr_vw, &hr_vh);
	int32_t hr_ox = (hr_vw - 320) / 2;
	int32_t hr_oy = (hr_vh - 200) / 2;
	bool hires_active = guimo_hal_hires_begin_sprite("intro", hr_vw, hr_vh,
	                                                 hr_ox + 0x53, hr_oy + 5,
	                                                 intro_spr_w, intro_spr_h);
	if (hires_active) {
		guimo_hal_hires_set_fade(0.0f);
		guimo_hal_hires_set_overlay_vga_screen(1.0f, hr_ox, hr_oy - 25);
	}
	{
		int a, b2, c2, d2, e2, f2;
		int x0 = 0;

		do {
			unsigned char *p = b60 + 4;
			int s600 = c0c << 7;
			uint8_t *ov_buf = 0;
			int32_t ov_w = 0, ov_h = 0;
			if (hires_active) {
				int32_t cur_vw = 320, cur_vh = 200;
				guimo_hal_hires_get_sprite_canvas(&cur_vw, &cur_vh);
				if (cur_vw != hr_vw || cur_vh != hr_vh) {
					hr_vw = cur_vw;
					hr_vh = cur_vh;
					hr_ox = (hr_vw - 320) / 2;
					hr_oy = (hr_vh - 200) / 2;
					guimo_hal_hires_set_sprite_pos(hr_vw, hr_vh,
					                               hr_ox + 0x53, hr_oy + 5,
					                               intro_spr_w, intro_spr_h);
					guimo_hal_hires_set_overlay_vga_screen(1.0f, hr_ox, hr_oy - 25);
				}
				/* Render ONLY the 4 animated smoke puffs into the 320x200 VGA buffer
				 * using the authentic INTRO00.TCT translucency table (translucent=1)
				 * so overlapping puffs blend softly into each other, then screen-blend
				 * the result cleanly over the 2x-sized hi-res Guimo sprite. */
				g_3890(p, 0);
				for (i = 0; i <= 3; i++) {
					g_42a0(p, *(int *)(b60 + 0x5c84 + (c[i] >> 7) * 4),
					       x[i] >> 7, (y[i] >> 7) + 32, 0, 1);
					c[i] += dc[i];
					if (c[i] > 0x7ff) {
						ang[i] = 0;
						dang[i] = rnd(d10) + 1;
						amp[i] = rnd(s600);
						dy[i] = rnd(0x60) + 0x40;
						x[i] = cb7 << 7;
						y[i] = c4b << 7;
						c[i] = 0;
						dc[i] = rnd(12) + 0x18;
					} else {
						ang[i] += dang[i];
						if (ang[i] > 0x167)
							ang[i] -= 0x168;
						x0 = cb7 << 7;
						x[i] = x0 + (int)(g_73dec[ang[i]] * amp[i]);
						y[i] -= dy[i];
					}
				}
			} else if (guimo_hal_overscan_begin_menu_frame(&ov_buf, &ov_w, &ov_h)) {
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

				int32_t ox = (ov_w - 320) / 2;
				int32_t oy = (ov_h - 200) / 2;
				const uint8_t *base_spr = (const uint8_t *)(uintptr_t)(*(int *)(b60 + 0x5c80));
				const uint8_t *remap_tbl = *(const uint8_t *const *)(p + 0x610);
				int32_t bx0 = ov_w, by0 = ov_h, bx1 = 0, by1 = 0;

				blit_intro_spr_ov(ov_buf, ov_w, ov_h, base_spr, ox + 0x53, oy + 5, 0);
				union_spr_box(&bx0, &by0, &bx1, &by1, base_spr, ox + 0x53, oy + 5);

				for (i = 0; i <= 3; i++) {
					const uint8_t *puff = (const uint8_t *)(uintptr_t)(*(int *)(b60 + 0x5c84 + (c[i] >> 7) * 4));
					int32_t px = ox + (x[i] >> 7);
					int32_t py = oy + (y[i] >> 7);
					blit_intro_spr_ov(ov_buf, ov_w, ov_h, puff, px, py, remap_tbl);
					union_spr_box(&bx0, &by0, &bx1, &by1, puff, px, py);

					c[i] += dc[i];
					if (c[i] > 0x7ff) {
						ang[i] = 0;
						dang[i] = rnd(d10) + 1;
						amp[i] = rnd(s600);
						dy[i] = rnd(0x60) + 0x40;
						x[i] = cb7 << 7;
						y[i] = c4b << 7;
						c[i] = 0;
						dc[i] = rnd(12) + 0x18;
					} else {
						ang[i] += dang[i];
						if (ang[i] > 0x167)
							ang[i] -= 0x168;
						x0 = cb7 << 7;
						x[i] = x0 + (int)(g_73dec[ang[i]] * amp[i]);
						y[i] -= dy[i];
					}
				}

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
			} else {
				g_3890(p, 0);
				g_42a0(p, *(int *)(b60 + 0x5c80), 0x53, 5, 0, 0);
				for (i = 0; i <= 3; i++) {
					g_42a0(p, *(int *)(b60 + 0x5c84 + (c[i] >> 7) * 4),
					       x[i] >> 7, y[i] >> 7, 0, 1);
					c[i] += dc[i];
					if (c[i] > 0x7ff) {
						ang[i] = 0;
						dang[i] = rnd(d10) + 1;
						amp[i] = rnd(s600);
						dy[i] = rnd(0x60) + 0x40;
						x[i] = cb7 << 7;
						y[i] = c4b << 7;
						c[i] = 0;
						dc[i] = rnd(12) + 0x18;
					} else {
						ang[i] += dang[i];
						if (ang[i] > 0x167)
							ang[i] -= 0x168;
						x0 = cb7 << 7;
						x[i] = x0 + (int)(g_73dec[ang[i]] * amp[i]);
						y[i] -= dy[i];
					}
				}
			}
			g_41d0(p);
			if (redraw == 1) {
				redraw = 0;
				g_4630(p, 1);
			}
			{
				unsigned char flag = 0;
				int st;
				if (*(int *)(b60 + 0x4e6c) == 1 && (g_65e80(1, &f2, &e2, &d2, &c2, &b2, &a), b2 == 1))
					st = 1;
				else
					st = g_8516d;
				if (st == 1 || ((*(int *)(b60 + 0x4e6c) == 1 && (g_65e80(1, &f2, &e2, &d2, &c2, &b2, &a), 0)) || g_85150 == 1))
					flag = 1;
				if (flag)
					quit = 1;
			}
			if (*(int *)(b60 + 0x4e6c) == 1)
				g_65e80(1, &f2, &e2, &d2, &c2, &b2, &a);
			if (g_85135 == 1) {
				hit = 1;
				quit = 1;
			}
			if (--life <= 0)
				quit = 1;
		} while (quit == 0);
	}

	g_4550(b60 + 4, 1);
	if (hires_active)
		guimo_hal_hires_end_screen();
	g_3890(b60 + 4, 0);
	g_41d0(b60 + 4);
	return hit;
}
}
