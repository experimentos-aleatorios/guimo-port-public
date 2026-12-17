#include <stdint.h>
extern unsigned char g_29090[];
/* EXTRA_FLAGS: -O3 -fomit-frame-pointer -malign-jumps=2 -malign-functions=0 */

extern void g_1d5c4(void *, void *);

void t_212c8(void *p, void *q)
{
    *(unsigned int *)((char *)p + 0x1bc) = (uintptr_t)g_29090;
    g_1d5c4(p, q);
}
