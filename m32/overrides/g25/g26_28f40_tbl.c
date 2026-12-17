#include <stdint.h>
extern void g_1ce74(void);
extern void g_1d114(void);
extern void g_1d668(void);
extern void g_1d828(void);
extern void g_1de88(void);
extern void g_1ede8(void);
extern void g_1f0b8(void);
extern void g_20008(void);
extern void g_201f8(void);
extern void g_202e8(void);
extern void g_21298(void);
extern void g_21388(void);
extern void g_214f8(void);
extern void g_216b8(void);
extern void g_21868(void);
extern void g_21a38(void);
/* MATCHED 2590 B (0x28f40..0x2995e), lawcheck CLEAN */
/* row 0x28f40 (2590 B): const dword table + 20 ctor/registration wrappers.
   0x28f40..0x290c8 = 98 dwords of .text data (vtable-ish tables).
   0x290c8..0x2995e = wrappers: g_9740(self,a1..a5); set vptr; init; return self. */
extern void g_9740(void *, void *, void *, void *, void *, void *);
extern void g_1d3f4(void *);
extern void g_27c38(void *);
extern void g_26cb8(void *);
extern void g_268c8(void *);
extern void g_267a8(void *);
extern void g_25728(void *);
extern void g_25038(void *);
extern void g_24f58(void *);
extern void g_249a8(void *);
extern void g_247f8(void *);
extern void g_23068(void *);
extern void g_22ea8(void *);
extern void g_22cb8(void *);
extern void g_22a68(void *);
extern void g_21998(void *);
extern void g_21628(void *);
extern void g_212e8(void *);
extern void g_20248(void *);
extern void g_20168(void *);
extern void g_1f028(void *);

struct S28f40 {
    char pad_0[0x1bc];
    void *f_1bc;
    char pad_1[0x2a4 - 0x1bc - 4];
    int f_2a4;
};

const void * const t_28f40[98] = {
    (const void *)0, (const void *)&g_1ce74, (const void *)0, (const void *)&g_1d668, (const void *)0, (const void *)&g_1d828,
    (const void *)0, (const void *)&g_21a38, (const void *)0, (const void *)&g_1ede8, (const void *)0, (const void *)0,
    (const void *)0, (const void *)&g_21868, (const void *)0, (const void *)&g_1ce74, (const void *)0, (const void *)&g_1d668,
    (const void *)0, (const void *)&g_1d828, (const void *)0, (const void *)&g_1de88, (const void *)0, (const void *)&g_1ede8,
    (const void *)0, (const void *)&g_216b8, (const void *)0, (const void *)0, (const void *)0, (const void *)&g_214f8,
    (const void *)0, (const void *)&g_1ce74, (const void *)0, (const void *)&g_1d668, (const void *)0, (const void *)&g_1d828,
    (const void *)0, (const void *)&g_1de88, (const void *)0, (const void *)&g_1ede8, (const void *)0, (const void *)&g_21388,
    (const void *)0, (const void *)0, (const void *)0, (const void *)&g_21298, (const void *)0, (const void *)&g_1ce74,
    (const void *)0, (const void *)&g_1d668, (const void *)0, (const void *)&g_1d828, (const void *)0, (const void *)&g_202e8,
    (const void *)0, (const void *)&g_1ede8, (const void *)0, (const void *)0, (const void *)0, (const void *)&g_201f8,
    (const void *)0, (const void *)&g_1ce74, (const void *)0, (const void *)&g_1d668, (const void *)0, (const void *)&g_1d828,
    (const void *)0, (const void *)&g_1de88, (const void *)0, (const void *)&g_1ede8, (const void *)0, (const void *)0,
    (const void *)0, (const void *)&g_20008, (const void *)0, (const void *)&g_1ce74, (const void *)0, (const void *)&g_1d668,
    (const void *)0, (const void *)&g_1d828, (const void *)0, (const void *)&g_1f0b8, (const void *)0, (const void *)&g_1ede8,
    (const void *)0, (const void *)0, (const void *)0, (const void *)&g_1d114, (const void *)0, (const void *)&g_1ce74,
    (const void *)0, (const void *)&g_1d668, (const void *)0, (const void *)&g_1d828, (const void *)0, (const void *)&g_1de88,
    (const void *)0, (const void *)&g_1ede8,
};

