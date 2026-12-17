#include <stdint.h>
extern unsigned char g_1aecc[];
/* t_313b8: set a field on the first argument, then forward both arguments. */

struct item {
    char before[0x1bc];
    int status;
};

extern void g_1add0(void *first, void *second);

void t_313b8(struct item *p, void *value)
{
    p->status = (uintptr_t)g_1aecc;
    g_1add0(p, value);
}

__asm__(".align 4");
