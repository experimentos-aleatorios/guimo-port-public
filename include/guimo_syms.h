#ifndef GUIMO_SYMS_H
#define GUIMO_SYMS_H

#include "guimo_actor.h"
#include "guimo_sound.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Shared canonical declarations for core engine routines (prevents
 * mismatched extern signatures and intptr_t / reinterpret_cast hacks). */
extern void    g_9740(void *self, void *world, void *ctx_4, void *map, void *ctx_c, void *ctx_10);
extern void    g_1add0(void *self, int32_t flags);
extern void    g_49840(GuimoWorld *world, GuimoActor *actor, uint32_t x, uint32_t y, int32_t mode);
extern void    g_4be20(const GuimoWorld *world, const char *msg);
extern int32_t g_165f0(void *self, int32_t value);
extern int32_t g_9940(void *self);
extern int32_t g_98c0(void *self, int32_t mode);
extern void    g_9900(void *self, int32_t value, void *target);
extern int32_t g_9e60(void *self);
extern int32_t g_150c0(void *self);
extern int32_t g_15f30(void *self, int32_t vel_x, int32_t mode);
extern int32_t g_16410(void *self);
extern int32_t g_109a0(void *self);
extern int32_t g_169f0(void *self, const void *arg);
extern void    g_5daf0(void *self, int32_t value);

/* Canonical declarations for Phase A header-prep unification */
extern void    g_4770(void *self);
extern int32_t g_5d950(void *ctx, const void *arg);
extern int32_t g_5d9e0(void *self, int32_t volume);
extern void    g_5da90(void *self);
extern void    g_9234(void *self);
extern void    g_3930(void *self);
extern void   *g_3450(void *self);
extern void   *g_9144(void *self);
extern void   *g_5d830(void *self);
extern int32_t g_51fcc(void *ctx, int32_t secs, int32_t allow_skip);
extern int32_t g_65e80(int32_t joy, int32_t *up, int32_t *down, int32_t *left,
                       int32_t *right, int32_t *btn1, int32_t *btn2);

/* Virtual-method targets with uniform void*(self) signature */
extern int32_t g_1d114(void *self);
extern void    g_1ce74(void *self);
extern void    g_1ccf4(void *self);
extern void    g_1cd04(void *self);
extern void    g_1cd14(void *self);
extern void    g_1cd24(void *self);
extern void    g_1d3f4(void *self);
extern void    g_2c9f4(void *self);
extern void    g_2d9b4(void *self);
extern void    g_36ae8(void *self);

#ifdef __cplusplus
}
#endif

#endif /* GUIMO_SYMS_H */
