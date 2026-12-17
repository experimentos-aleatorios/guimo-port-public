/* m32 override for src/g64/g64_244d8.cpp
 * Preserves exact 32-bit ILP32 offsets from ../guimo-decomp-5th/src/g64/g64_244d8.cpp;
 * replaces C++ `virtual` dispatch with explicit DJGPP 2.7.2 8-byte vtable slot dispatch.
 */
extern "C" {
extern int g_8512c;
extern int g_7512c[];

extern void g_16c60(void *, int, int);
extern void g_24118(void *, void *);
extern int g_9940(void *);
extern void g_fb10(void *);
extern void g_11b60(void *);
extern void g_12a70(void *);
extern void g_1cd34(void *);
extern void g_1cd74(void *);
extern void g_1ce24(void *);
extern int g_17bb0(void *);
extern int g_188b0(void *);
extern int g_18ef0(void *);
extern void g_23df8(void *);
extern void g_24358(void *);
extern int g_15240(void *);
extern void g_1d024(void *);
extern void g_9e60(void *);
}

struct DjgppVtableSlot {
    short delta;
    short index;
    void *fn;
};

struct World {
    char pad[0x167c];
    int f167c;
};

struct Base {
    char pad0[0x14];
    World *f14;
    char pad18[0x30];
    int f48;
    char pad4c[0xc];
    int f58;
    char pad5c[0x40];
    int f9c;
    int fa0;
    int fa4;
    char pada8[0x48];
    int ff0;
    char padf4[0xc4];
    int f1b8;
    const DjgppVtableSlot *vptr; /* +0x1bc: 1997 DJGPP vtable pointer */

    inline void v2() {
        typedef void (*Vfn)(void *);
        ((Vfn)vptr[2].fn)((char *)this + vptr[2].delta);
    }
};

struct T : Base {
    char pad1c0[0x1c];
    int f1dc;
    char pad1e0[0xc4];
    int f2a4;
    int f2a8;
    int f2ac;
    int f2b0;
    int f2b4;
    int f2b8;
    int f2bc;
    char pad2c0[0x4c];
    int f30c;
    char b310[0x384];
    char b694[0x384];
    char pada18[0xc];
    int fa24;
};

static inline bool rand_zero(int n)
{
    if (g_8512c <= 0x3fff)
        return (g_7512c[g_8512c++] % n) == 0;
    g_8512c = 0;
    return (g_7512c[0] % n) == 0;
}

extern "C" int t_244d8(T *self)
{
    if (self->fa24 == 1) {
        g_16c60(self, 0, 0);
        self->fa24 = 0;
    }
    if (self->ff0 == 3)
        return 1;
    self->f9c = self->f30c;
    if (self->f2a8 <= 49) {
        self->f2a8++;
        self->f2a4 = 0;
    } else {
        self->f2a8++;
        self->f2a4 = 1;
        if (self->f2a8 > 99) {
            self->f2a8 = 0;
            self->f2a4 = 0;
            self->f48 -= 5;
            g_24118(self, self->b694);
        }
    }
    if (!g_9940(self))
        return 0;
    if (self->fa4 == 6)
        return 1;
    if (self->fa4 == 1)
        g_fb10(self);
    if (self->fa4 == 4)
        g_11b60(self);
    if (self->fa4 == 3)
        g_12a70(self);
    g_1cd34(self);
    g_1cd74(self);
    g_1ce24(self);
    self->v2();
    switch (g_17bb0(self)) {
    case 0:
        self->f2b0 = 2;
        break;
    case 1:
        self->f2b0 = 0;
        break;
    case 2:
        self->f2b0 = 1;
        break;
    }
    switch (g_188b0(self)) {
    case 0:
        self->f2b4 = 2;
        break;
    case 1:
        self->f2b4 = 0;
        break;
    case 2:
        self->f2b4 = 1;
        break;
    }
    switch (g_18ef0(self)) {
    case 1:
        self->f2b8 = 0;
        break;
    case 0:
    case 2:
        self->f2b8 = 2;
        break;
    }
    g_23df8(self);
    if (self->f58 > self->f2bc) {
        self->f48 += (self->f58 - self->f2bc) * 5;
        self->f2bc = self->f58;
    }
    if (self->f48 > 110) {
        if (rand_zero(100) && self->f14->f167c <= 5) {
            g_24358(self);
            self->f48 -= 100;
        }
    }
    if (self->f1dc > 0) {
        if (g_15240(self) == 1) {
            self->f48--;
            self->f1dc = 0;
        }
    }
    g_1d024(self);
    g_9e60(self);
    if (self->f48 < 0) {
        self->f1b8 = 0;
        self->fa4 = 6;
    }
    self->f30c = self->f9c;
    self->f9c = 3;
    return 1;
}
