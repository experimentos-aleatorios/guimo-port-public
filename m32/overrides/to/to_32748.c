#include <stdint.h>
extern unsigned char g_1aecc[];
/* Reconstruction of row 0x32748: write a constant into a struct field,
 * then forward the two arguments to the shared helper at 0x1add0. */
extern void g_1add0(void *p, int kind);

void t_32748(void *p, int kind)
{
    *(int *)((char *)p + 0x1bc) = (uintptr_t)g_1aecc;
    g_1add0(p, kind);
}
