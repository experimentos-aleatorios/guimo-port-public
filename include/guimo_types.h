#ifndef GUIMO_TYPES_H
#define GUIMO_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Portable fixed-width aliases */
typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int8_t   s8;
typedef int16_t  s16;
typedef int32_t  s32;

/* Standard allocator wrappers (replacing DJGPP g_667b0 / g_6679c / g_667f4) */
static inline void *guimo_alloc(size_t n) { return malloc(n); }
static inline void *guimo_calloc(size_t count, size_t size) { return calloc(count, size); }
static inline void  guimo_free(void *ptr) { free(ptr); }

/* Portable framebuffer / viewport descriptor (canonical prefix shared by
 * GuimoG2, GuimoG5, GuimoViewport, and GuimoMap; fits in GuimoSession::gfx[0x800]). */
typedef struct GuimoViewport {
    uint8_t *pixels;       /* +0x000: framebuffer / backbuffer */
    int32_t  pitch;        /* +0x008: row stride (320 or 336) */
    uint8_t  pal[768];     /* +0x00c: active 8-bit RGB palette */
    uint8_t  pal2[768];    /* +0x30c: backup 8-bit RGB palette */
    void    *handle;       /* +0x610: FIO archive handle */
    int32_t  mode;         /* +0x618: display / vsync mode */
    void    *tct_buf;      /* +0x620: 64 KiB 256x256 translucency LUT */
    int32_t  src_x;        /* +0x628 */
    int32_t  src_stride;   /* +0x62c */
    int16_t  clip_x0;      /* +0x630 */
    int16_t  clip_y0;      /* +0x632 */
    int16_t  clip_x1;      /* +0x634 */
    int16_t  clip_y1;      /* +0x636 */
    uint16_t width;        /* +0x638 */
    uint16_t height;       /* +0x63a */
} GuimoViewport;

/* Portable sprite / tile pointer bank */
typedef struct GuimoSpriteBank {
    uint8_t *frames[256];
    int32_t  count;
    int32_t  flag;
} GuimoSpriteBank;

/* Portable FIO archive / stream reader */
typedef struct GuimoFio {
    int32_t  fd;
    uint32_t offset;
    uint32_t size;
    uint8_t *buf;
    int32_t  eof;
} GuimoFio;

/* Canonical global resource pointer (replaces conflicting int32_t/void* externs) */
extern void *g_85acc;

#ifdef __cplusplus
}
#endif

#endif /* GUIMO_TYPES_H */
