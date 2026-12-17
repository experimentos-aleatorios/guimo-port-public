#include <stdint.h>
extern unsigned char g_85233[];
/* Reconstruction of the 32-byte row at 0x92d4.
 *
 * A counted loop walks a pointer downward from a fixed address,
 * zeroing one byte per iteration; the counter runs 255 down to 0,
 * so 256 bytes are cleared.
 */
void t_92d4(void)
{
    int i = 255;
    unsigned char *p = (unsigned char *)g_85233;

    do {
        *p = 0;
        --p;
    } while (--i >= 0);
}

/* one trailing alignment pad (layout only) */
__asm__(".align 4");
