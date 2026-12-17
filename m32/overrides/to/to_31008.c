#include <stdint.h>
extern unsigned char g_1aecc[];
/* reconstruction of row 0x31008: store a status word, then notify callback */
extern void g_1add0(void *ctx, void *arg);

struct row_31008 {
    char reserved[0x1bc];
    int status;
};

void t_31008(struct row_31008 *p, void *arg)
{
    p->status = (uintptr_t)g_1aecc;
    g_1add0(p, arg);
}
