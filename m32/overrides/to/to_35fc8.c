#include <stdint.h>
extern unsigned char g_1aecc[];
/* Reconstruction of the 0x35fc8 row:
 *   mov 0x4(%esp),%edx
 *   mov 0x8(%esp),%eax
 *   movl $0x1aecc,0x1bc(%edx)
 *   push %eax
 *   push %edx
 *   call 0x1add0
 *   add $0x8,%esp
 *   ret
 */
extern void g_1add0(void *context, void *value);

void t_35fc8(void *context, void *value)
{
    *(unsigned int *)((char *)context + 0x1bc) = (uintptr_t)g_1aecc;
    g_1add0(context, value);
}
