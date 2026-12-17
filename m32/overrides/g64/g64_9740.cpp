#include <stddef.h>
#include <stdint.h>
extern "C" {
extern unsigned char g_1aecc[];
}
/* m32 override for src/g64/g64_9740.cpp (row 0x9740, 384 B).
 *
 * Base actor constructor `Actor::Actor(int a1, int a2, int a3, int a4, int a5)`.
 * Preserves exact 32-bit ILP32 field offsets and semantics from upstream, and
 * also zero-initializes particle/morph state fields `f18c..f1a4` (`+0x18c..+0x1a4`,
 * notably `f1a4`, the saved `f168` slot read by `t_19540`/`t_16c60` mode 2).
 *
 * Upstream 1997 `t_1a450` (shatter effect) sets `p->f168 = 1` without saving
 * `p->f1a4 = p->f168` and finishes by calling `g_19540(p, 2, 0)` which executes
 * `p->f168 = p->f1a4` (and `t_19540`/`t_16c60` mode 0 `k == 0` early exits do
 * the same). Leaving `f1a4` uninitialized reads fresh 0x00 pages on DOS/glibc
 * but reads 0xbebebebe under ASan (`malloc_fill_byte=0xbe`) or `MALLOC_PERTURB_`,
 * leaving `actor->f168` non-zero (skipped as dead by `t_150c0` / `g31` collision).
 */

extern "C" void g_9920(void *b);

struct Actor {
    int f00;
    int f04;
    int f08;
    int f0c;
    int f10;
    int f14;
    char pad18[0xb4 - 0x18];
    int fb4;
    char padb8[0xc0 - 0xb8];
    int fc0;
    int fc4;
    char padc8[0xd4 - 0xc8];
    int fd4;
    char padd8[0xec - 0xd8];
    int fec;
    int ff0;
    int ff4;
    int ff8;
    int ffc;
    int f100;
    int f104;
    int f108;
    int f10c;
    int f110;
    int f114;
    int f118;
    char pad11c[0x160 - 0x11c];
    int f160;
    int f164;
    int f168;
    int f16c;
    int f170;
    int f174;
    int f178;
    int f17c;
    int f180;
    int f184;
    int f188;
    int f18c;
    int f190;
    int f194;
    int f198;
    int f19c;
    int f1a0;
    int f1a4;
    int f1a8;
    int f1ac;
    int f1b0;
    int f1b4;
    int f1b8;
    void *vptr;

    Actor(int a1, int a2, int a3, int a4, int a5);
    void init(int a1, int a2, int a3, int a4, int a5);
};

static_assert(offsetof(Actor, f168) == 0x168, "Actor::f168 offset");
static_assert(offsetof(Actor, f18c) == 0x18c, "Actor::f18c offset");
static_assert(offsetof(Actor, f1a4) == 0x1a4, "Actor::f1a4 offset");
static_assert(offsetof(Actor, vptr) == 0x1bc, "Actor::vptr offset");

Actor::Actor(int a1, int a2, int a3, int a4, int a5)
{
    init(a1, a2, a3, a4, a5);
}

void Actor::init(int a1, int a2, int a3, int a4, int a5)
{
    vptr = (void *)g_1aecc;
    f04 = a2;
    f08 = a3;
    f0c = a4;
    f10 = a5;
    f14 = a1;
    g_9920(this);
    fb4 = 1;
    ff0 = 0;
    f1a8 = 0;
    fc4 = 0;
    f168 = 0;
    f164 = 0;
    f118 = 0;
    f114 = 0;
    f110 = 0;
    f10c = 0;
    f108 = 0;
    f104 = 0;
    f100 = 0;
    ff8 = 0;
    ffc = 0;
    fd4 = 0;
    fc0 = 0;
    f1b4 = 0;
    f174 = 0;
    f1b0 = 0;
    f1ac = 0;
    f16c = 0;
    f170 = 0;
    f160 = 0;
    fec = 1;
    f1b8 = 1;
    f184 = 0;
    f180 = 0;
    f17c = 0;
    f178 = 0;
    f188 = 0;
    f18c = 0;
    f190 = 0;
    f194 = 0;
    f198 = 0;
    f19c = 0;
    f1a0 = 0;
    f1a4 = 0;
}

extern "C" void t_9740(Actor *self, int a1, int a2, int a3, int a4, int a5)
{
    self->init(a1, a2, a3, a4, a5);
}

__asm__(".align 4");
