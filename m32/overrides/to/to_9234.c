#include <stdint.h>
extern unsigned char g_85238[];
extern unsigned char g_85248[];
/* Reconstruction of row 0x9234: two cdecl calls with their shared 12-byte
   stack cleanup.  The trailing alignment pad reproduces the original
   translation unit's .text section boundary. */
extern void g_680f0(int, void *);
extern void g_680b0(void *);

void t_9234(void)
{
    g_680f0(9, (void *)g_85238);
    g_680b0((void *)g_85248);
}

__asm__(".align 4");
