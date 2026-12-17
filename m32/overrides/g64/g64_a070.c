/* m32 override for src/g64/g64_a070.c
 * Preserves exact 32-bit ILP32 offsets and semantics from ../guimo-decomp-5th/src/g64/g64_a070.c;
 * adds a guimo_interp_draw_only guard so 0-step interpolated render frames draw sprites
 * cleanly without advancing animation frame counters.
 */

extern void g_16c60(void *b, int a, int flag);
extern void g_19540(void *b, int a, int flag);
extern void g_1a450(void *b, int a, int flag);
extern void g_a2f0(void *b, int flag);
extern void g_652c(void *screen, void *sprite, int x, int y, int dir, int remap);
extern int  guimo_interp_draw_only;

typedef struct {
    int start;
    int end;
    int mode;
} Anim;

typedef struct {
    void *p[0x64];
    unsigned char delay[0x1f4];
    Anim anim[10];
    unsigned char w;
    unsigned char h;
    char pad3fe[2];
    int total_frames;
    int split_body;
} B60;

typedef struct {
    char pad00[0x08];
    void *f8;
    char pad0c[0x34];
    unsigned int f40;
    unsigned int f44;
    char pad48[0x18];
    B60 *b60;
    int f64;
    int f68;
    int f6c;
    int f70;
    unsigned char f74;
    char pad75[3];
    int f78;
    int f7c;
    unsigned char f80;
    char pad81[3];
    int f84;
    int f88;
    int f8c;
    int f90;
    unsigned char f94;
    char pad95[3];
    int f98;
    int f9c;
    int fa0;
    int fa4;
    char pada8[0x48];
    int ff0;
    char padf4[0x10];
    int f104;
    char pad108[0x5c];
    int f164;
} Actor;

void t_a070(Actor *b, int flag)
{
    int start, end, mode;

    if (b->f104 == 1) {
        if (b->ff0 == 3)
            g_16c60(b, 1, flag);
        if (b->ff0 == 4)
            g_19540(b, 1, flag);
        if (b->ff0 == 5)
            g_1a450(b, 1, flag);
        return;
    }

    if (b->b60->split_body != 0) {
        g_a2f0(b, flag);
        return;
    }

    if (!guimo_interp_draw_only)
        b->f70 = 0;

    if (b->f8c == 1 && b->fa4 != 6) {
        start = b->b60->anim[b->f88].start;
        end = b->b60->anim[b->f88].end;
        mode = b->b60->anim[b->f88].mode;
    } else {
        if (!guimo_interp_draw_only)
            b->f8c = 0;
        start = b->b60->anim[b->fa4].start;
        end = b->b60->anim[b->fa4].end;
        mode = b->b60->anim[b->fa4].mode;
    }

    if (!guimo_interp_draw_only && b->f64 != b->fa4) {
        b->f6c = 0;
        b->f78 = 1;
        b->f74 = b->b60->delay[start];
    }

    b->f68 = b->f6c + start;

    if (!flag) {
        int idx = start + b->f6c;
        if (idx >= b->b60->total_frames)
            idx = b->b60->total_frames - 1;
        if (idx < 0)
            idx = 0;
        if (b->f9c == 3)
            g_652c(b->f8, b->b60->p[idx],
                   b->f40 >> 7, b->f44 >> 7, 0, b->f164);
        else
            g_652c(b->f8, b->b60->p[idx],
                   b->f40 >> 7, b->f44 >> 7, 1, b->f164);
    }

    if (guimo_interp_draw_only)
        return;

    if (mode != 0) {
        b->f74--;
        if (b->f74 == 0) {
            int next_idx;
            b->f6c += b->f78;
            next_idx = b->f6c + start;
            if (next_idx >= 0 && next_idx < 0x1f4)
                b->f74 = b->b60->delay[next_idx];
        }
    }

    if (b->f6c > end - start || b->f6c < 0) {
        switch (mode) {
        case 1:
            b->f6c = end - start;
            if (b->f8c == 1) {
                b->f8c = 0;
                b->f6c = b->f90;
                b->f78 = b->f98;
                b->f74 = b->f94;
                start = b->b60->anim[b->fa4].start;
            }
            break;
        case 2:
            b->f6c = 0;
            break;
        case 3:
            b->f78 = -b->f78;
            b->f6c += b->f78;
            if (b->f8c == 1 && b->f78 > 0) {
                b->f8c = 0;
                b->f6c = b->f90;
                b->f78 = b->f98;
                b->f74 = b->f94;
                start = b->b60->anim[b->fa4].start;
            }
            break;
        }
        b->f70 = 1;
        b->f74 = b->b60->delay[start + b->f6c];
    }
}
