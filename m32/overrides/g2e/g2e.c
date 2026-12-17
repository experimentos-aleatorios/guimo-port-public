/* m32 override for src/g2e/g2e.c
 * Preserves exact 32-bit ILP32 offsets from ../guimo-decomp-5th/src/g2e/g2e.c;
 * replaces %ebp-frame-dependent inline asm in g2e_3890 with portable 32-bit C memset.
 */
#include <string.h>

typedef struct G2E {
    char pad[8];
    unsigned char *buf;         /* +0x8 */
} G2E;

void g2e_pad0(void)
{
}

void g2e_3890(G2E *s, unsigned char c)
{
    memset(s->buf, c, 0xfa00);
}

void t_3890(G2E *s, unsigned char c)
{
    g2e_3890(s, c);
}
