#include <stdint.h>
extern unsigned char g_1aecc[];
/* Reconstruction for row 0x2b604:
 *   mov 0x4(%esp),%edx       ; p
 *   mov 0x8(%esp),%eax       ; v
 *   movl $0x1aecc,0x1bc(%edx); p->field = 0x1aecc
 *   push %eax; push %edx; call g_1add0; add $8,%esp; ret
 */
extern void g_1add0(void *p, int v);

void t_2b604(void *p, int v)
{
    *(unsigned int *)((char *)p + 0x1bc) = (uintptr_t)g_1aecc;
    g_1add0(p, v);
}
