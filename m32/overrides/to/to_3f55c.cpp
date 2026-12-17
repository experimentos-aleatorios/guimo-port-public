#include <stdint.h>
extern "C" {
extern unsigned char g_1aecc[];
}
extern "C" {

void g_1add0(void *, void *);

void t_3f55c(void *p, void *a)
{
    *(unsigned int *)((char *)p + 0x1bc) = (uintptr_t)g_1aecc;
    g_1add0(p, a);
}

}
