/* m32 override for src/g64/g64_4a510.cpp
 * Preserves exact 32-bit ILP32 offsets and semantics from
 * ../guimo-decomp-5th/src/g64/g64_4a510.cpp; unlinks any spatial-list node in
 * w->f1f58c (previous frame) and w->f1f598 (current frame) referencing an actor
 * right before freeing it via g_1add0(actor, 3), eliminating mid-frame ASan
 * heap-use-after-free in t_14aa0 / t_150c0 when f20 == 9 actors retire.
 */

#include <stddef.h>

extern "C" {
extern void g_4b600(void *, void *);
extern void *g_667c0(int);
extern void g_1add0(void *, int);
extern void g_6679c(void *);
}

struct Actor {
    char pad0[0x20];
    int f20;            /* 0x20 */
    int f24;            /* 0x24 */
    char pad1[0x58 - 0x28];
    int f58;            /* 0x58 */
};

struct Node {
    Node *prev;         /* 0x00 */
    int x1;             /* 0x04 */
    int y1;             /* 0x08 */
    int x2;             /* 0x0c */
    int y2;             /* 0x10 */
    Actor *data;        /* 0x14 */
    Node *next;         /* 0x18 */
};

struct World {
    char pad0[0x159c];
    int f159c[106];            /* 0x159c */
    char pad1[0x1f57c - 0x1744];
    Node *f1f57c;              /* 0x1f57c */
    Node *f1f580;              /* 0x1f580 */
    Node *f1f584;              /* 0x1f584 */
    int f1f588;                /* 0x1f588 */
    Node *f1f58c;              /* 0x1f58c (prev-frame spatial list head) */
    Node *f1f590;              /* 0x1f590 (prev-frame spatial list cur)  */
    Node *f1f594;              /* 0x1f594 (prev-frame spatial list tail) */
    Node *f1f598;              /* 0x1f598 (cur-frame spatial list head)  */
    Node *f1f59c;              /* 0x1f59c (cur-frame spatial list cur)   */
    Node *f1f5a0;              /* 0x1f5a0 (cur-frame spatial list tail)  */
    int f1f5a4;                /* 0x1f5a4 */
    Node *f1f5a8;              /* 0x1f5a8 */
    Node *f1f5ac;              /* 0x1f5ac */
    char pad3[0x1f670 - 0x1f5b0];
    int f1f670;                /* 0x1f670 */
};

static_assert(offsetof(World, f1f58c) == 0x1f58c, "World::f1f58c offset");
static_assert(offsetof(World, f1f598) == 0x1f598, "World::f1f598 offset");
static_assert(offsetof(World, f1f5a4) == 0x1f5a4, "World::f1f5a4 offset");
static_assert(offsetof(World, f1f670) == 0x1f670, "World::f1f670 offset");

static inline void unlink_spatial_nodes(Node **head, Node **cur, Node **tail, const Actor *a)
{
    Node *n = *head;
    while (n != 0) {
        Node *next = n->next;
        if (n->data == a) {
            if (n->prev != 0)
                n->prev->next = n->next;
            else
                *head = n->next;
            if (n->next != 0)
                n->next->prev = n->prev;
            else
                *tail = n->prev;
            if (*cur == n)
                *cur = n->next;
            g_6679c(n);
        }
        n = next;
    }
}

static inline void destroy_actor_safe(World *w, Actor *a)
{
    if (a == 0)
        return;
    unlink_spatial_nodes(&w->f1f58c, &w->f1f590, &w->f1f594, a);
    unlink_spatial_nodes(&w->f1f598, &w->f1f59c, &w->f1f5a0, a);
    g_1add0(a, 3);
}

extern "C" void t_4a510(World *w)
{
    Node *next_cur = 0;
    Node *tmp;

    w->f159c[w->f1f580->data->f24]--;

    if (w->f1f580->data->f24 == 0x38)
        g_4b600(w, w->f1f580->data);

    if (w->f1f580->prev != 0)
        w->f1f580->prev->next = w->f1f580->next;
    else
        w->f1f57c = w->f1f580->next;

    if (w->f1f580->next != 0) {
        w->f1f580->next->prev = w->f1f580->prev;
        next_cur = w->f1f580->next;
    } else {
        w->f1f584 = w->f1f584->prev;
    }

    if (w->f1f580->data->f20 == 5)
        w->f1f670 += w->f1f580->data->f58;

    Actor *a = w->f1f580->data;
    if (a->f20 != 9) {
        if (w->f1f5a8 == 0) {
            w->f1f5a8 = w->f1f5ac = (Node *)g_667c0(sizeof(Node));
            w->f1f5ac->data = a;
            w->f1f5ac->prev = w->f1f5a8->next = 0;
        } else {
            tmp = (Node *)g_667c0(sizeof(Node));
            tmp->data = a;
            w->f1f5ac->next = tmp;
            tmp->prev = w->f1f5ac;
            tmp->next = 0;
            w->f1f5ac = tmp;
        }
        if (w->f1f5a4 <= 49) {
            w->f1f5a4++;
        } else {
            w->f1f5a8->next->prev = 0;
            tmp = w->f1f5a8;
            w->f1f5a8 = tmp->next;
            destroy_actor_safe(w, tmp->data);
            g_6679c(tmp);
        }
    } else {
        destroy_actor_safe(w, a);
    }

    g_6679c(w->f1f580);
    w->f1f580 = next_cur;
}
