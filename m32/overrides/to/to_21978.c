#include <stdint.h>
extern unsigned char g_29090[];
struct row21978 {
    char pad[0x1bc];
    unsigned long marker;
};

extern void g_1d5c4(void *, void *);

void t_21978(struct row21978 *p, void *arg)
{
    p->marker = (uintptr_t)g_29090;
    g_1d5c4(p, arg);
}
