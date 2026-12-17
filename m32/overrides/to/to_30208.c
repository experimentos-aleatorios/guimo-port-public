#include <stdint.h>
extern unsigned char g_1aecc[];
/* EXTRA_FLAGS: -fomit-frame-pointer */
extern void g_1add0(void *p, void *v);

void t_30208(void *p, void *v)
{
    *(int *)((char *)p + 0x1bc) = (uintptr_t)g_1aecc;
    g_1add0(p, v);
}
