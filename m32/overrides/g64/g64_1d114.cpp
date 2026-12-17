/* m32 override for src/g64/g64_1d114.cpp
 * Preserves exact 32-bit ILP32 offsets from ../guimo-decomp-5th/src/g64/g64_1d114.cpp;
 * replaces C++ `virtual` dispatch with explicit DJGPP 2.7.2 8-byte vtable slot dispatch.
 */
extern "C" {
extern int g_9940(void *);
extern void g_11b60(void *);
extern void g_fb10(void *);
extern void g_12a70(void *);
extern int g_108d0(void *);
extern int g_150c0(void *);
extern void g_a750(void *);
extern int g_a790(void *);
extern void g_15240(void *);
extern void g_9e60(void *);
extern double g_1d104;
}

struct DjgppVtableSlot {
    short delta;
    short index;
    void *fn;
};

struct ActorBase {
    char pad0[0x30];
    int f30;
    char pad34[0x14];
    int f48;
    char pad4c[0x58];
    int fa4;
    char pada8[0x4];
    void *fac;
    char padb0[0x10c];
    const DjgppVtableSlot *vptr; /* +0x1bc: 1997 DJGPP vtable pointer */

    inline void call_slot(int slot) {
        typedef void (*Vfn)(void *);
        ((Vfn)vptr[slot].fn)((char *)this + vptr[slot].delta);
    }
    inline void v1() { call_slot(2); }
    inline void v2() { call_slot(3); }
    inline void v3() { call_slot(4); }
    inline void v4() { call_slot(5); }
    inline void v5() { call_slot(6); }
};

struct Actor : ActorBase {
    int f1c0;
    char pad1c4[0x8];
    int f1cc;
    int f1d0;
    int f1d4;
    int f1d8;
    int f1dc;
    char pad1e0[0x28];
    void *f208;
    char pad20c[0x4];
    int f210;
    int f214;
    int f218;
    char pad21c[0x44];
    int f260;
    char pad264[0x3c];
    int f2a0;
};

extern "C" int t_1d114(Actor *self)
{
    if (!g_9940(self))
        return 0;

    if (self->fa4 == 6)
        return 1;
    if (self->fa4 == 4)
        g_11b60(self);
    if (self->fa4 == 1)
        g_fb10(self);
    if (self->fa4 == 3)
        g_12a70(self);

    if (g_108d0(self) == 1)
        self->f214 = 1;
    if (g_108d0(self) == 0)
        self->f214 = 0;

    if (self->f2a0 > 0) {
        self->f2a0--;
        self->f218 = 2;
    } else if (self->f48 != -1) {
        if (self->f48 <= self->f30 / 3)
            self->f218 = 2;
        else if (!(self->f48 > g_1d104 * self->f30))
            self->f218 = 1;
        else
            self->f218 = 0;
    } else {
        self->f218 = 0;
    }

    int r = g_150c0(self);
    if (r == 1) {
        self->f208 = self->fac;
        self->f210 = 1;
    } else if (r != 0x45) {
        self->f210 = 0;
    }

    self->v1();
    self->v2();
    self->v3();
    self->v4();
    self->v5();
    self->f1c0 = 0;

    if (self->f1d4 > 0 && self->fa4 == 3)
        self->fa4 = 4;
    if (self->f1cc > 0)
        g_a750(self);
    if (self->f1d8 > 0) {
        if (g_a790(self) == 0)
            self->f260 = 1;
        else
            self->f260 = 0;
    } else {
        if (self->fa4 == 2)
            self->fa4 = 1;
        self->f260 = 0;
    }
    if (self->f1dc > 0)
        g_15240(self);
    if (self->f1d0 > 0 && self->fa4 != 3)
        g_12a70(self);

    self->f1cc = 0;
    self->f1d0 = 0;
    self->f1d4 = 0;
    self->f1d8 = 0;
    self->f1dc = 0;
    g_9e60(self);
    return 1;
}
