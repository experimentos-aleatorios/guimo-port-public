#include <stdint.h>
extern unsigned char g_29090[];
/* Reconstruction of row 0x26788: a setter followed by a two-argument call. */
extern void g_1d5c4(void *obj, void *value);

void t_26788(void *obj, void *value)
{
    *(unsigned int *)((char *)obj + 0x1bc) = (uintptr_t)g_29090;
    g_1d5c4(obj, value);
}
