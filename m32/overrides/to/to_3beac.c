#include <stdint.h>
extern unsigned char g_1aecc[];
/* Reconstruction of the 28-byte row at 0x3beac.
 *
 *   mov 0x4(%esp),%edx          p = first argument
 *   mov 0x8(%esp),%eax          q = second argument
 *   movl $0x1aecc,0x1bc(%edx)   p->status = 0x1aecc
 *   push %eax ; push %edx       cdecl: push q, then p
 *   call g_1add0
 *   add $0x8,%esp               caller cleans the two arguments
 */
extern void g_1add0(void *p, void *q);

void t_3beac(void *p, void *q)
{
    *(unsigned int *)((char *)p + 0x1bc) = (uintptr_t)g_1aecc;
    g_1add0(p, q);
}
