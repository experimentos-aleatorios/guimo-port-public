#include <stdint.h>
extern unsigned char g_1aecc[];
/* Reconstruction of the 32-B row at 0x34ef8.
 * Frameless, -O3 cdecl: args arrive in 4(%esp), 8(%esp), and the
 * callee cleans up the two pushed arguments itself.
 */
extern void g_1add0(void *row, void *ctx);

void t_34ef8(void *row, void *ctx)
{
    *(unsigned long *)((char *)row + 0x1bc) = (uintptr_t)g_1aecc;
    g_1add0(row, ctx);
}
