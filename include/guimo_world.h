#ifndef GUIMO_WORLD_H
#define GUIMO_WORLD_H

#include "guimo_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GuimoListNode {
    void                 *data;
    struct GuimoListNode *prev;
    struct GuimoListNode *next;
} GuimoListNode;

typedef struct GuimoWorldItem {
    void   *ptr;
    int32_t flags;
} GuimoWorldItem;

/* Scene / world context (originally accessed via actor->world / +0x14) */
typedef struct GuimoWorld {
    GuimoWorldItem *items;
    void           *meta;
    int32_t         item_count;
    GuimoListNode  *list_head;  /* original +0x1f58c */
    GuimoListNode  *list_cur;   /* original +0x1f590 */
    GuimoListNode  *list_tail;  /* original +0x1f594 */
    int32_t        *mode_ptr;   /* original +0x1f5e8 */
    int32_t         event_flag; /* original +0x1f5ec */
    int32_t         scroll_x;
    int32_t         scroll_y;
    int32_t         state;
    int32_t         flag_c;
} GuimoWorld;

#ifdef __cplusplus
}
#endif

#endif /* GUIMO_WORLD_H */
