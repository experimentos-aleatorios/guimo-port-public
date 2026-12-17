/* m32 override for src/g64/g64_a2f0.c
 * Preserves exact 32-bit ILP32 offsets and semantics from ../guimo-decomp-5th/src/g64/g64_a2f0.c;
 * adds a guimo_interp_draw_only guard so 0-step interpolated render frames draw split-body
 * sprites (Guimo & bosses) cleanly without advancing animation frame counters.
 */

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
    char pad90[0x0c];
    int f9c;
    int fa0;
    int fa4;
    char pada8[0xbc];
    int f164;
    char pad168[0x44];
    int f1ac;
} Actor;

void t_a2f0(Actor *b, int flag)
{
    int l_start, l_end, l_mode;
    int u_start, u_end, u_mode;
    int total, half;

    total = b->b60->total_frames;
    half = total >> 1;

    if (!guimo_interp_draw_only)
        b->f70 = 0;

    if (b->f8c == 1 && b->fa4 != 6) {
        u_start = b->b60->anim[b->f88].start;
        u_end = b->b60->anim[b->f88].end;
        u_mode = b->b60->anim[b->f88].mode;
    } else {
        if (!guimo_interp_draw_only)
            b->f8c = 0;
        u_start = b->b60->anim[b->fa4].start;
        u_end = b->b60->anim[b->fa4].end;
        u_mode = b->b60->anim[b->fa4].mode;
    }

    l_start = b->b60->anim[b->fa4].start;
    l_end = b->b60->anim[b->fa4].end;
    l_mode = b->b60->anim[b->fa4].mode;

    if (!guimo_interp_draw_only && b->f64 != b->fa4) {
        b->f6c = 0;
        b->f78 = 1;
        b->f74 = b->b60->delay[l_start];
        if (b->f8c == 0) {
            b->f7c = 0;
            b->f84 = 1;
            b->f80 = b->b60->delay[half + u_start];
        }
    }

    b->f68 = b->f6c + l_start;

    if (!flag) {
        int lidx = l_start + b->f6c;
        if (lidx >= total) lidx = total - 1;
        if (lidx < 0) lidx = 0;
        if (b->f9c == 3)
            g_652c(b->f8, b->b60->p[lidx],
                   b->f40 >> 7, b->f44 >> 7, 0, b->f164);
        else
            g_652c(b->f8, b->b60->p[lidx],
                   b->f40 >> 7, b->f44 >> 7, 1, b->f164);
    }

    if (!flag) {
        int idx = half + u_start + b->f7c;
        if (idx >= total)
            idx = total - 1;
        if (idx < 0)
            idx = 0;
        if (b->f9c == 3) {
            g_652c(b->f8, b->b60->p[idx],
                   b->f40 >> 7, (b->f44 >> 7) + b->f1ac, 0, b->f164);
        } else {
            g_652c(b->f8, b->b60->p[idx],
                   b->f40 >> 7, (b->f44 >> 7) + b->f1ac, 1, b->f164);
        }
    }

    if (guimo_interp_draw_only)
        return;

    if (l_mode != 0) {
        b->f74--;
        if (b->f74 == 0) {
            int next_idx;
            b->f6c += b->f78;
            next_idx = b->f6c + l_start;
            if (next_idx >= 0 && next_idx < 0x1f4)
                b->f74 = b->b60->delay[next_idx];
        }
    }

    if (u_mode != 0) {
        b->f80--;
        if (b->f80 == 0) {
            int next_idx;
            b->f7c += b->f84;
            next_idx = half + u_start + b->f7c;
            if (next_idx >= 0 && next_idx < 0x1f4)
                b->f80 = b->b60->delay[next_idx];
        }
    }

    if (b->f6c > l_end - l_start || b->f6c < 0) {
        switch (l_mode) {
        case 1:
            b->f6c = l_end - l_start;
            break;
        case 2:
            b->f6c = 0;
            break;
        case 3:
            b->f78 = -b->f78;
            b->f6c += b->f78;
            break;
        }
        b->f74 = b->b60->delay[l_start + b->f6c];
    }

    if (b->f7c > u_end - u_start || b->f7c < 0) {
        switch (u_mode) {
        case 1:
            b->f7c = u_end - u_start;
            break;
        case 2:
            b->f7c = 0;
            break;
        case 3:
            b->f84 = -b->f84;
            b->f7c += b->f84;
            break;
        }
        b->f70 = 1;
        if (b->f8c == 1)
            b->f8c = 0;
        b->f80 = b->f74;
        b->f7c = b->f6c;
        b->f84 = b->f78;
    }
}
