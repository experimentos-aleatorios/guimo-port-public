#include <stdint.h>
extern unsigned char g_1aecc[];
/* Reconstruction of row 0x2b564.
 * Two cdecl arguments; store the 16-bit-derived constant into the field at
 * offset 0x1bc of the first argument, then tail-call the helper with both.
 */
extern void g_1add0(void *first, void *second);

void t_2b564(void *p, void *second)
{
    *(unsigned int *)((char *)p + 0x1bc) = (uintptr_t)g_1aecc;
    g_1add0(p, second);
}
