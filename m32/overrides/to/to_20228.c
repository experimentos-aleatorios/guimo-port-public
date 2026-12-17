#include <stdint.h>
extern unsigned char g_29090[];
/* t_20228: set a field on the object, then notify the callback. */
extern void g_1d5c4(void *p, int value);

void t_20228(void *p, int value)
{
    *(int *)((char *)p + 0x1bc) = (uintptr_t)g_29090;
    g_1d5c4(p, value);
}
