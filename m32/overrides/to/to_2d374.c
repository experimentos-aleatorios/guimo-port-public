#include <stdint.h>
extern unsigned char g_1aecc[];
struct row_ctx {
    char pad[0x1bc];
    int state;
};

extern void g_1add0(void *ctx, void *arg);

void t_2d374(struct row_ctx *ctx, void *arg)
{
    ctx->state = (uintptr_t)g_1aecc;
    g_1add0(ctx, arg);
}
