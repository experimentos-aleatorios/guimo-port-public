/* m32 override for src/g25/g27_491d0.cpp
 * Preserves exact 32-bit ILP32 behavior in normal 320x192 mode, and anchors
 * HUD elements to the expanded viewport corners in --overscan mode:
 *   - Weapon icon + 3-digit ammo: top-left  (same +16px left, +y_weap top)
 *   - Life bar:                   bottom-left  (same +16px left, same bottom margin)
 *   - 8-digit score counter:      bottom-right (same 22px right margin, same bottom margin)
 */
extern "C" {
extern void g_652c(void *surface, int img, int x, int y, int flip, int zero);
extern int guimo_hal_overscan_get_target(unsigned char **out_buf, int *out_w, int *out_h,
                                         int *out_x0, int *out_y0);
extern bool guimo_hal_hires_font_available(void);
extern void guimo_hal_hires_text_glyph(unsigned char ch, int x, int y, int orig_w, int orig_h);
extern int guimo_interp_draw_only;

typedef struct {
    char pad0[0x30];
    int max_hp;          /* 0x30 */
    char pad1[0x48 - 0x34];
    int cur_hp;          /* 0x48 */
    char pad2[0x58 - 0x4c];
    int score_base;      /* 0x58 */
    char pad3[0x15c - 0x5c];
    int weapon_id;       /* 0x15c */
    char pad4[0x200 - 0x160];
    int ammo[0x40];      /* 0x200 */
    char pad5[0x304 - 0x300];
    int ammo_slot;       /* 0x304 */
} Actor;

typedef struct {
    char pad0[0x14];
    Actor *d;            /* 0x14 */
} Node;

typedef struct {
    char pad0[0x14];
    int mode;            /* 0x14 */
} ScaleObj;

typedef struct {
    char pad0[0x1ddd8];
    int spr_score[10];   /* 0x1ddd8 */
    char pad1[0x1e120 - 0x1de00];
    int spr_life[256];   /* 0x1e120 */
    int life_cnt;        /* 0x1e520 */
    char pad2[0x1ed38 - 0x1e524];
    int spr_ammo[10];    /* 0x1ed38 */
    char pad3[0x1f140 - 0x1ed60];
    int spr_weap[9];     /* 0x1f140..0x1f160 */
    char pad4[0x1f55c - 0x1f164];
    int pow10[10];       /* 0x1f55c */
    char pad5[0x1f58c - 0x1f584];
    Node *player;        /* 0x1f58c */
    char pad6[0x1f5c8 - 0x1f590];
    int flag;            /* 0x1f5c8 */
    char pad7[0x1f5e8 - 0x1f5cc];
    ScaleObj *scale;     /* 0x1f5e8 */
    char pad8[0x1f644 - 0x1f5ec];
    int cur_hp;          /* 0x1f644 */
    int max_hp;          /* 0x1f648 */
    int f64c;            /* 0x1f64c */
    int score;           /* 0x1f650 */
    char pad9[0x1f660 - 0x1f654];
    int y_life;          /* 0x1f660 */
    int y_score;         /* 0x1f664 */
    int y_weap;          /* 0x1f668 */
    char pad10[0x1f7a0 - 0x1f66c];
    char surface[0x1fe08 - 0x1f7a0]; /* 0x1f7a0 */
    short ox;            /* 0x1fe08 */
    short oy;            /* 0x1fe0a */
} Game;

void t_491d0(Game *p)
{
    int cx, i0, i1, i2, w, d;
    int left_x = p->ox;
    int right_x = p->ox;
    int top_y = p->oy;
    int life_y = p->oy + 200 - p->y_life;
    int score_y = p->oy + 200 - p->y_score;

    unsigned char *ov_buf = 0;
    int ov_w = 0, ov_h = 0, ov_x0 = 0, ov_y0 = 0;
    int use_ov = guimo_hal_overscan_get_target(&ov_buf, &ov_w, &ov_h, &ov_x0, &ov_y0);
    if (use_ov) {
        /* Uniform 16px corner margins in --overscan:
         *   - Top-left weapon+ammo: x = +16, settled y = 12 + 4 = +16
         *   - Bottom-left life bar (active h=23): x = +16, settled y = ov_h - 39 (16px from bottom)
         *   - Bottom-right 8-digit score (ones digit at +278, w=20, active h=23):
         *     right_x = ov_x0 + ov_w - 314 -> right edge at ov_w - 16, settled y = ov_h - 39 (16px from bottom)
         */
        left_x = ov_x0;
        right_x = ov_x0 + (ov_w - 314);
        top_y = ov_y0 + 12;
        life_y = ov_y0 + ov_h - ((p->y_life * 39 + 16) / 32);
        score_y = ov_y0 + ov_h - ((p->y_score * 39 + 16) / 32);
    }

    if (p->flag == 0) {
        p->cur_hp = p->player->d->cur_hp;
        p->max_hp = p->player->d->max_hp;
        p->score = p->player->d->score_base * 10;
    }

    cx = p->life_cnt;
    i0 = cx - 1;
    if (p->flag == 0) {
        int hp = p->cur_hp;
        if (hp != -1) {
            i0 = (p->max_hp - hp) * (cx - 2) / p->max_hp;
            if (i0 > cx - 2)
                i0 = cx - 2;
        }
    } else {
        i0 = cx - 2;
    }

    g_652c(p->surface, p->spr_life[i0], left_x + 0x10, life_y, 0, 0);
    if (!guimo_interp_draw_only && p->y_life <= 0x1f)
        p->y_life++;

    if (p->flag == 0) {
        switch (p->player->d->weapon_id) {
        case 0x13: g_652c(p->surface, p->spr_weap[0], left_x + 0x10, top_y + p->y_weap, 0, 0); break;
        case 0x26: g_652c(p->surface, p->spr_weap[1], left_x + 0x10, top_y + p->y_weap, 0, 0); break;
        case 0x3b: g_652c(p->surface, p->spr_weap[2], left_x + 0x10, top_y + p->y_weap, 0, 0); break;
        case 0x45: g_652c(p->surface, p->spr_weap[3], left_x + 0x10, top_y + p->y_weap, 0, 0); break;
        case 0x11: g_652c(p->surface, p->spr_weap[4], left_x + 0x10, top_y + p->y_weap, 0, 0); break;
        case 0x4d: g_652c(p->surface, p->spr_weap[5], left_x + 0x10, top_y + p->y_weap, 0, 0); break;
        case 0x53: g_652c(p->surface, p->spr_weap[6], left_x + 0x10, top_y + p->y_weap, 0, 0); break;
        case 0x56: g_652c(p->surface, p->spr_weap[7], left_x + 0x10, top_y + p->y_weap, 0, 0); break;
        case 0x58: g_652c(p->surface, p->spr_weap[8], left_x + 0x10, top_y + p->y_weap, 0, 0); break;
        }

        i1 = p->player->d->ammo[p->player->d->ammo_slot];
        if (i1 != -1) {
            w = 2;
            do {
                if (i1 < p->pow10[w]) {
                    g_652c(p->surface, p->spr_ammo[0],
                           left_x + 0x16 + (2 - w) * 6,
                           top_y + 0x19 + p->y_weap, 0, 0);
                } else {
                    d = i1 / p->pow10[w];
                    g_652c(p->surface, p->spr_ammo[d],
                           left_x + 0x16 + (2 - w) * 6,
                           top_y + 0x19 + p->y_weap, 0, 0);
                    i1 -= d * p->pow10[w];
                }
                w--;
            } while (w >= 0);
        }
        if (!guimo_interp_draw_only && p->y_weap <= 3)
            p->y_weap++;
    }

    i2 = p->score;
    if (i2 != 0) {
        bool use_hr = guimo_hal_hires_font_available();
        int ox = use_ov ? ov_x0 : (int)p->ox;
        int oy = use_ov ? ov_y0 : (int)p->oy;
        int gy = (score_y - oy) + (use_ov ? 0 : 4);
        switch (p->scale->mode) {
        case 2: i2 *= 2; break;
        case 3: i2 *= 4; break;
        }
        d = 0;
        w = 7;
        do {
            if (i2 < p->pow10[w]) {
                if (d == 1) {
                    int sx = right_x + 0x83 + (7 - w) * 0x15;
                    if (use_hr) {
                        int gw = *(const unsigned short *)(unsigned int)p->spr_score[0];
                        guimo_hal_hires_text_glyph((unsigned char)'0', sx - ox, gy, gw, 28);
                    } else {
                        g_652c(p->surface, p->spr_score[0], sx, score_y, 0, 0);
                    }
                }
            } else {
                int sx = right_x + 0x83 + (7 - w) * 0x15;
                d = i2 / p->pow10[w];
                if (use_hr) {
                    int gw = *(const unsigned short *)(unsigned int)p->spr_score[d];
                    guimo_hal_hires_text_glyph((unsigned char)('0' + d), sx - ox, gy, gw, 28);
                } else {
                    g_652c(p->surface, p->spr_score[d], sx, score_y, 0, 0);
                }
                i2 -= d * p->pow10[w];
                d = 1;
            }
            w--;
        } while (w >= 0);
        if (!guimo_interp_draw_only && d == 1 && p->y_score <= 0x1f)
            p->y_score++;
    }
}
}
