#include <stdint.h>
extern unsigned char g_1aecc[];
extern void g_1add0(void *p, void *q);

struct g_state {
    char before[0x1bc];
    int count;
};

void t_2ff68(struct g_state *s, void *arg)
{
    s->count = (uintptr_t)g_1aecc;
    g_1add0(s, arg);
}
