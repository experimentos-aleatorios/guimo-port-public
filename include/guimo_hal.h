#ifndef GUIMO_HAL_H
#define GUIMO_HAL_H

#include "guimo_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define GUIMO_SCREEN_W 320
#define GUIMO_SCREEN_H 200
#define GUIMO_VIEW_W   320
#define GUIMO_VIEW_H   192

typedef struct GuimoHalConfig {
    bool    headless;
    int32_t scale;
    const char *title;
} GuimoHalConfig;

typedef enum GuimoDisplayMode {
    GUIMO_DISP_WINDOWED      = 0, /* Normal resizable windowed mode */
    GUIMO_DISP_FS_KEEP_SCALE = 1, /* 1st Alt+Enter: fullscreen keeping windowed scale, centered */
    GUIMO_DISP_FS_INT_SCALE  = 2, /* 2nd Alt+Enter: fullscreen largest pixel-perfect integer scale */
    GUIMO_DISP_FS_FIT_SCALE  = 3, /* 3rd Alt+Enter: fullscreen non-pixel-perfect aspect-fit scale */
    GUIMO_DISP_MODE_COUNT    = 4
} GuimoDisplayMode;

/* Lifecycle */
bool     guimo_hal_init(const GuimoHalConfig *cfg);
void     guimo_hal_shutdown(void);
bool     guimo_hal_poll_events(void);
int      guimo_hal_run_decoupled(int (*game_fn)(void *userdata), void *userdata);
void     guimo_hal_set_smooth(bool enabled);
bool     guimo_hal_is_smooth(void);
void     guimo_hal_set_speed(double mult);
double   guimo_hal_get_speed(void);
uint64_t guimo_hal_get_stage_period_us(void);
bool     guimo_hal_is_paced_window(void);
bool     guimo_hal_use_interp(void);
int32_t  guimo_hal_get_refresh_hz(void);
uint64_t guimo_hal_now_us(void);
extern int32_t guimo_interp_draw_only;
void     guimo_hal_note_stage_step(int32_t steps, int32_t elapsed_ms);
void     guimo_hal_set_no_vsync(bool enabled);
bool     guimo_hal_is_no_vsync(void);
void     guimo_hal_set_fps_overlay(bool enabled);
bool     guimo_hal_is_fps_overlay(void);
void     guimo_hal_set_invincible(bool enabled);
bool     guimo_hal_is_invincible(void);
void     guimo_hal_set_weapons(bool enabled);
bool     guimo_hal_is_weapons(void);
void     guimo_hal_set_instant_clear(bool enabled);
bool     guimo_hal_is_instant_clear(void);
void     guimo_hal_set_hires(bool enabled, const char *dir);
void     guimo_hal_set_hires_fallback_dir(const char *dir);
bool     guimo_hal_is_hires(void);
bool     guimo_hal_hires_begin_screen(const char *asset_name);
bool     guimo_hal_hires_begin_screen_fit(const char *asset_name, float fit_fraction);
bool     guimo_hal_hires_begin_screen_fill_h(const char *asset_name);
bool     guimo_hal_hires_begin_sprite(const char *asset_name,
                                      int32_t virt_w, int32_t virt_h,
                                      int32_t spr_x, int32_t spr_y,
                                      int32_t spr_w, int32_t spr_h);
void     guimo_hal_hires_set_sprite_pos(int32_t virt_w, int32_t virt_h,
                                        int32_t spr_x, int32_t spr_y,
                                        int32_t spr_w, int32_t spr_h);
void     guimo_hal_hires_get_sprite_canvas(int32_t *out_virt_w, int32_t *out_virt_h);
void     guimo_hal_hires_preload_sprite(const char *asset_name, int32_t virt_h, int32_t spr_h);
void     guimo_hal_hires_set_overlay_vga(float alpha, int32_t vga_x, int32_t vga_y);
void     guimo_hal_hires_set_overlay_vga_screen(float gain, int32_t vga_x, int32_t vga_y);
void     guimo_hal_hires_set_underlay_overscan(bool enabled);
void     guimo_hal_hires_set_overlay_overscan(bool enabled);
bool     guimo_hal_hires_is_active(void);
void     guimo_hal_hires_end_screen(void);
void     guimo_hal_hires_set_fade(float brightness);
void     guimo_hal_hires_set_grayscale(bool enabled);
bool     guimo_hal_hires_font_available(void);
void     guimo_hal_hires_text_begin(int32_t virt_w, int32_t virt_h);
void     guimo_hal_hires_text_glyph(uint8_t ch, int32_t x, int32_t y, int32_t orig_w, int32_t orig_h);
bool     guimo_hal_hires_stage_bg_begin(const char *asset_name);
void     guimo_hal_hires_stage_preload(const char *bg_name, const char *tile_prefix, int32_t num_banks);
bool     guimo_hal_hires_stage_bg_active(void);
void     guimo_hal_hires_stage_bg_set_view(float u0, float v0, float u1, float v1,
                                           float vx0, float vy0, float vx1, float vy1);
void     guimo_hal_hires_stage_bg_disable_frame(void);
void     guimo_hal_hires_stage_bg_end(void);
void     guimo_hal_hires_tiles_reset_map(void);
void     guimo_hal_hires_tiles_record_slot(int32_t bank, int32_t slot, uint16_t orig_tile);
bool     guimo_hal_hires_tiles_begin(const char *stage_prefix, int32_t num_banks);
bool     guimo_hal_hires_tiles_active(void);
void     guimo_hal_hires_tiles_clear_frame(int32_t virt_w, int32_t virt_h,
                                           int32_t clip_x, int32_t clip_y,
                                           int32_t clip_w, int32_t clip_h);
void     guimo_hal_hires_tiles_push_slot(int32_t layer, int32_t bank, int32_t slot,
                                         int32_t sx, int32_t sy, int32_t wx, int32_t wy);
void     guimo_hal_hires_tiles_begin_hud_layer(void);
void     guimo_hal_hires_tiles_end_hud_layer(void);
void     guimo_hal_hires_tiles_capture_vga_hud(const uint8_t *src, int32_t stride);
void     guimo_hal_hires_tiles_end(void);
void     guimo_hal_hires_voyage_begin(const uint8_t saved_pal768[768],
                                      const uint8_t voyage_pal768[768]);
void     guimo_hal_hires_voyage_end(void);
void     guimo_hal_set_quit_unwind(void (*fn)(int status));
void     guimo_hal_set_overscan(bool enabled);
bool     guimo_hal_is_overscan(void);
void     guimo_hal_overscan_begin_frame(int32_t map_w_tiles, int32_t map_h_tiles,
                                        int32_t cam_x, int32_t cam_y);
bool     guimo_hal_overscan_begin_menu_frame(uint8_t **out_buf, int32_t *out_w, int32_t *out_h);
void     guimo_hal_overscan_set_dirty_rect(int32_t x, int32_t y, int32_t w, int32_t h);
bool     guimo_hal_overscan_active(void);
bool     guimo_hal_overscan_get_target(uint8_t **out_buf, int32_t *out_w, int32_t *out_h,
                                       int32_t *out_x0, int32_t *out_y0);
void     guimo_hal_overscan_get_size(int32_t *out_w, int32_t *out_h);
void     guimo_hal_overscan_set_suspend(bool suspend);
void     guimo_hal_overscan_capture_minimap(const uint8_t *src, int32_t stride);
void     guimo_hal_compute_overscan_viewport(GuimoDisplayMode mode,
                                             int32_t out_w, int32_t out_h,
                                             int32_t init_scale,
                                             int32_t *out_ov_w, int32_t *out_ov_h,
                                             int32_t *out_dst_x, int32_t *out_dst_y,
                                             int32_t *out_dst_w, int32_t *out_dst_h);
GuimoDisplayMode guimo_hal_cycle_display_mode(void);
GuimoDisplayMode guimo_hal_get_display_mode(void);
void     guimo_hal_compute_display_rect(GuimoDisplayMode mode,
                                        int32_t out_w, int32_t out_h,
                                        int32_t saved_w, int32_t saved_h,
                                        int32_t *out_x, int32_t *out_y,
                                        int32_t *out_rect_w, int32_t *out_rect_h);

/* VGA Mode 13h framebuffer & palette (replaces G20 0x41d0/0x4220/0x614c/0x64ac/0x8fdc) */
void     guimo_hal_set_palette(const uint8_t pal768[768]);
void     guimo_hal_present_320x200(const uint8_t *fb);
void     guimo_hal_present_fade(void);
void     guimo_hal_flush_window(void);
bool     guimo_hal_get_window_info(int32_t *out_w, int32_t *out_h, bool *out_resizable);
void     guimo_hal_clear_and_palette(const uint8_t pal768[768]);
void     guimo_g20_present_320x200(const void *gfx_obj);
void     guimo_g20_clear_and_palette(const void *gfx_obj);
void     guimo_hal_present_viewport_320x192(const uint8_t *src, int32_t stride);
void     guimo_hal_clear_viewport_320x192(uint8_t *dst, int32_t stride);
void     guimo_g20_present_viewport_320x192(const void *map_obj);
void     guimo_g20_clear_viewport_320x192(void *map_obj);
void     guimo_hal_copy_viewport_320x192(uint8_t *dst, const uint8_t *src, int32_t stride);

/* Keyboard scancode & ASCII text input (AT Set-1 + DOS conio kbhit/getch) */
void     guimo_hal_push_scancode(uint8_t scancode);
int32_t  guimo_hal_ascii_kbhit(void);
int32_t  guimo_hal_ascii_getch(void);
void     guimo_hal_ascii_flush(void);

/* Audio output (SDL2 stereo 16-bit PCM + deterministic headless mixer) */
typedef void (*GuimoAudioFillFn)(int16_t *out_interleaved, int32_t frames, void *userdata);
bool     guimo_hal_audio_init(int32_t sample_rate);
void     guimo_hal_audio_shutdown(void);
void     guimo_hal_audio_set_callback(GuimoAudioFillFn fn, void *userdata);
void     guimo_hal_mix_stereo_i16(int16_t *out_interleaved, int32_t frames,
                                  const int32_t *left, const int32_t *right,
                                  const int32_t *sfx);

/* DOS compatibility shims (hal_dos_compat.c) */
int32_t  guimo_dos_int86(int32_t intno, void *inregs, void *outregs);
int32_t  guimo_dos_dpmi_noop(void);
void     guimo_dos_delay(uint32_t ms);
int32_t  guimo_dos_biostime(int32_t cmd, int32_t newtime);
void     guimo_dos_conio_noop(void);
int32_t  guimo_dos_kbhit(void);
int32_t  guimo_dos_getch(void);
char    *guimo_dos_strupr(char *s);
int32_t  guimo_dos_getfileattr(const char *path, uint32_t *attr);
int32_t  guimo_dos_setfileattr(const char *path, uint32_t attr);
int32_t  guimo_dos_getdiskfree(uint32_t drive, void *df_out);

/* Deterministic frame & timing inspection (for smoke & oracle parity tests) */
const uint8_t *guimo_hal_framebuffer(void);
uint32_t       guimo_hal_frame_crc32(void);
uint64_t       guimo_hal_ticks_ms(void);
void           guimo_hal_delay_ms(uint32_t ms);

/* DOS hardware I/O & IRQ boundary shims */
uint8_t  guimo_inportb(uint16_t port);
void     guimo_outportb(uint16_t port, uint8_t value);
uint8_t  guimo_port_in(uint16_t port);
void     guimo_port_out(uint16_t port, uint8_t value);
uint8_t  inportb(uint16_t port);
void     outportb(uint16_t port, uint8_t value);
void     guimo_disable_interrupts(void);
void     guimo_enable_interrupts(void);
uint16_t guimo_get_code_segment(void);
void     guimo_mouse_reset(uint16_t *ax_out);

#ifdef __cplusplus
}
#endif

#endif /* GUIMO_HAL_H */
