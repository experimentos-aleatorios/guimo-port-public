#include <stdint.h>
extern unsigned char g_1aecc[];
/* EXTRA_FLAGS:  */
extern void g_1add0(void *first, void *second);

void t_2c924(void *state, void *value)
{
    *(unsigned int *)((char *)state + 0x1bc) = (void *)g_1aecc;
    g_1add0(state, value);
}
