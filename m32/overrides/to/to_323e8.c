#include <stdint.h>
extern unsigned char g_1aecc[];
/* EXTRA_FLAGS: */
extern void g_1add0(void *p, void *q);

void t_323e8(void *p, void *q)
{
    *(unsigned int *)((char *)p + 0x1bc) = (uintptr_t)g_1aecc;
    g_1add0(p, q);
}
