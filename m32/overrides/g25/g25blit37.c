/* m32 override for src/g25/g25blit37.c
 * Preserves exact 32-bit ILP32 offsets from ../guimo-decomp-5th/src/g25/g25blit37.c;
 * replaces DJGPP inline asm + .byte 0xf3, 0xa5 with clean 32-bit C.
 */
#include <string.h>

void t_037f0(char *p, char *q, int mode)
{
    unsigned char *src = (unsigned char *)q + 4;
    unsigned char *dst = *(unsigned char **)(p + 8);
    int i;

    if (mode == 0) {
        memcpy(dst, src, 64000);
    } else if (mode == 1) {
        for (i = 0; i < 64000; i++) {
            unsigned char px = src[i];
            if (px != 0)
                dst[i] = px;
        }
    }
}
