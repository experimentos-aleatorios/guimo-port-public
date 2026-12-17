#include <stdint.h>
extern unsigned char g_1aecc[];
/* EXTRA_FLAGS: -O3 -Wall -fomit-frame-pointer */
extern void g_1add0(void *, void *);

void t_36858(void *p, void *a)
{
    *(unsigned int *)((char *)p + 0x1bc) = (uintptr_t)g_1aecc;
    g_1add0(p, a);
}
