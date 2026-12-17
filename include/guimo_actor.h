#ifndef GUIMO_ACTOR_H
#define GUIMO_ACTOR_H

#include "guimo_types.h"
#include "guimo_vtable.h"
#include "guimo_map.h"
#include "guimo_world.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Canonical portable actor/entity struct (replaces all per-file shadow
 * structs and raw 32-bit byte-offset padding layouts). */
typedef struct GuimoActor {
    /* Context links */
    void             *ctx_4;          /* +0x04 */
    GuimoMap         *map;            /* +0x08 */
    void             *ctx_c;          /* +0x0c */
    void             *ctx_10;         /* +0x10 */
    GuimoWorld       *world;          /* +0x14 */
    struct GuimoActor *target;        /* +0x1c */
    struct GuimoActor *target_secondary; /* +0xb0 */
    int32_t           f20;            /* +0x20 */
    struct GuimoActor *owner;         /* +0xac */

    /* Kinematics & position */
    uint16_t          fire_delay;     /* +0x34 (move_accel / player fire delay) */
    uint16_t          move_speed;     /* +0x36 */
    uint16_t          jump_step;      /* +0x38 */
    uint16_t          step_y;         /* +0x3a */
    uint8_t           decel_y;        /* +0x3e */
    uint32_t          x;              /* +0x40 */
    uint32_t          y;              /* +0x44 */
    int32_t           vel_x;          /* +0x48 (also player cur_hp) */
    int32_t           max_hp;         /* +0x30 (player max_hp) */
    int32_t           vel_y;
    uint16_t          fire_cooldown;  /* +0x4c */
    uint16_t          sight_range;    /* +0x4e */
    uint16_t          rand_mod;       /* +0x50 */
    uint16_t          step;           /* +0x52 */
    uint16_t          speed;          /* +0x54 */
    int32_t           f58;            /* +0x58 */
    uint16_t          timer;          /* +0xa8 */
    uint16_t          speed_saved;    /* +0xaa */
    int32_t           dir;            /* +0x9c */
    int32_t           anim_dir;       /* +0xa0 */
    int32_t           yoff;           /* +0x1ac */

    /* Animation, collision & state machine */
    int32_t          *anim_table;     /* +0x5c */
    GuimoFrameSet    *frame_set;      /* +0x60 */
    int32_t           state;          /* +0x64 */
    int32_t           cur_frame;      /* +0x68 */
    int32_t           frame_offset;   /* +0x6c */
    int32_t           dead;           /* +0x70 */
    uint8_t           delay_counter;  /* +0x74 */
    int32_t           frame_step;     /* +0x78 */
    int32_t           upper_offset;   /* +0x7c */
    uint8_t           upper_delay;    /* +0x80 */
    int32_t           upper_step;     /* +0x84 */
    int32_t           override_anim;  /* +0x88 */
    int32_t           override_flag;  /* +0x8c */
    int32_t           restore_offset; /* +0x90 */
    uint8_t           restore_delay;  /* +0x94 */
    int32_t           restore_step;   /* +0x98 */
    int32_t           stage;          /* +0xa4 */
    int32_t           sub_state;      /* +0xb4 */
    uint8_t           width;          /* +0xc8 */
    uint8_t           height;         /* +0xc9 */
    uint8_t           right_x;        /* +0xca */
    uint8_t           left_x;         /* +0xcb */
    uint8_t           probe_x[5];     /* +0xcc..+0xd0 */
    int32_t           mask_active;    /* +0xd4 */
    uint32_t          mask_x0;        /* +0xd8 */
    uint32_t          mask_y0;        /* +0xdc */
    uint32_t          mask_x1;        /* +0xe0 */
    uint32_t          mask_y1;        /* +0xe4 */
    struct GuimoActor *mask_anim;     /* +0xe8 */
    int32_t           flag_ec;        /* +0xec */
    int32_t           active;         /* +0xf0 */
    int32_t           saved_stage;    /* +0xf4 */
    int32_t           flag_f8;        /* +0xf8 */
    int32_t           flag_fc;        /* +0xfc */
    int32_t           disabled;       /* +0x100 */
    int32_t           special_flag;   /* +0x104 */
    int32_t           flag_108;       /* +0x108 */
    int32_t           flag_10c;       /* +0x10c */
    int32_t           fire_disabled;  /* +0x110 */
    int32_t           move_locked;    /* +0x114 */
    int32_t           flag_118;       /* +0x118 */
    int32_t           weapon_id;      /* +0x15c */
    int32_t           remap;          /* +0x164 */
    int32_t           flag_168;       /* +0x168 */
    int32_t           muzzle_dy1;     /* +0x16c */
    int32_t           muzzle_dx;      /* +0x170 */
    int32_t          *scatter_x;      /* +0x178 */
    int32_t          *scatter_y;      /* +0x17c */
    int32_t          *scatter_vx;     /* +0x180 */
    int32_t          *scatter_vy;     /* +0x184 */
    uint8_t          *scatter_px;     /* +0x188 */
    int32_t           scatter_count;  /* +0x18c */
    int32_t           scatter_timer;  /* +0x190 */
    int32_t           scatter_saved_168; /* +0x1a4 */
    int32_t           teardown_flag;  /* +0x2a8 */

    /* Vtable & subclass extensions */
    const GuimoVtableSlot *vtable;    /* +0x1bc */
    int32_t           extra_vel;      /* +0x1c0 */
    int32_t           extra_1c4;      /* +0x1c4 */
    int32_t           extra_1c8;      /* +0x1c8 */
    int32_t           weapon_ids[16];
    int32_t           weapon_ammo[64];
    int32_t           slot_icon[16];
    int32_t           slot_param1[16];
    int32_t           slot_param2[16];
    int32_t           weapon_count;

    /* Player input, aiming, crouch, and kid-mode state (+0x304..+0x378) */
    uint16_t          active_icon;
    uint16_t          display_icon;
    int32_t           cur_slot;
    int32_t           action_cooldown;
    int32_t           reset_pending;
    int32_t           invert_facing;
    int32_t           is_crouching;
    int32_t           aim_dir;
    int32_t           aim_timer;
    int32_t           kid_dir;
    int32_t           kid_timer;
    int32_t           kid_mode;
    int32_t           kid_toggle_armed;
    int32_t           key_up;
    int32_t           key_down;
    int32_t           key_left;
    int32_t           key_right;
    int32_t           key_fire;
    int32_t           key_alt;
    int32_t           key_kid;
    int32_t           any_dir;
    int32_t           cycle_weapon;
    int32_t           alt_up;
    int32_t           alt_down;
    int32_t           alt_left;
    int32_t           alt_right;
    int32_t           prev_key_alt;
    int32_t           alt_aim_ready;

    /* Shared enemy/AI subclass state (unified from per-TU shadow structs) */
    uint8_t           f18[4];
    uint8_t           f1a;
    int32_t           actor_kind;     /* +0x24 */
    uint16_t          f3c;            /* +0x3c */
    int32_t           fc0;
    int32_t           fc4;
    int32_t           f160;
    int32_t           f174;
    uint32_t          f194;
    uint32_t          f198;
    int32_t           f19c;
    int32_t           f1a0;
    int32_t           f1a8;
    int32_t           f1b0;
    int32_t           f1b4;
    int32_t           f1b8;
    int32_t           f1cc;
    int32_t           f1d0;
    int32_t           f1d4;
    int32_t           f1d8;
    int32_t           f1dc;
    int32_t           f1e0;
    int32_t           f1e4;
    int32_t           f1e8;
    struct GuimoActor *f1ec;
    struct GuimoActor *f1f0;
    struct GuimoActor *f1f4;
    struct GuimoActor *f1f8;
    struct GuimoActor *f1fc;
    int32_t           f200;
    int32_t           f204;
    struct GuimoActor *f208;
    struct GuimoActor *f20c;
    int32_t           f210;
    int32_t           f214;
    int32_t           f218;
    int32_t           f21c;
    int32_t           f220;
    int32_t           f224;
    int32_t           f228;
    int32_t           f22c;
    int32_t           f230;
    int32_t           f234;
    int32_t           f238;
    int32_t           f23c;
    int32_t           f240;
    int32_t           f244;
    int32_t           f248;
    int32_t           f24c;
    int32_t           f250;
    int32_t           f254;
    int32_t           f258;
    int32_t           f25c;
    int32_t           f260;
    int32_t           f264;
    int32_t           f268;
    int32_t           f26c;
    uint32_t          f270;
    uint32_t          f274;
    int32_t           f278;
    int32_t           f27c;
    int32_t           f280;
    int32_t           f284;
    int32_t           f288;
    int32_t           f28c;
    int32_t           f290;
    int32_t           f294;
    int32_t           f298;
    int32_t           f29c;
    int32_t           f2a0;
    int32_t           f2a4;
    int32_t           f2ac;
    int32_t           f2b0;
    int32_t           f2b4;
    int32_t           f2b8;
    int32_t           f2c0;
    int32_t           f320;
} GuimoActor;

/* Global pseudo-random lookup table (originally g_8512c / g_7512c) */
extern int32_t       g_8512c;
extern int32_t       g_7512c[];

static inline GuimoActor *guimo_alloc_actor(void)
{
    /* Reserve 512 B of zeroed subclass extension headroom for derived actor
     * views (GuimoDispActor, GuimoTickActor, etc.) cast from GuimoActor*. */
    return (GuimoActor *)calloc(1, sizeof(GuimoActor) + 512u);
}

static inline int32_t guimo_rand(void)
{
    if (g_8512c <= 0x3fff)
        return g_7512c[g_8512c++];
    g_8512c = 0;
    return g_7512c[0];
}

static inline void guimo_actor_bbox(const GuimoActor *p,
                                    int32_t *x1, int32_t *y1,
                                    int32_t *x2, int32_t *y2)
{
    const GuimoFrameMeta *m = &p->frame_set->meta[p->cur_frame];
    *x1 = (int32_t)((int64_t)m->xoff * 128) + (int32_t)p->x;
    *y1 = (int32_t)(((int64_t)m->yoff + p->yoff) * 128) + (int32_t)p->y;
    *x2 = (int32_t)(((int64_t)p->width - ((int64_t)m->pad_right + 1)) * 128) + (int32_t)p->x;
    *y2 = (int32_t)(((int64_t)p->height - ((int64_t)m->pad_bottom + 1)) * 128) + (int32_t)p->y;
}

#ifdef __cplusplus
}
#endif

#endif /* GUIMO_ACTOR_H */
