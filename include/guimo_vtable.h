#ifndef GUIMO_VTABLE_H
#define GUIMO_VTABLE_H

#include "guimo_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Portable representation of GCC 2.7.2.1 C++ vtable slots */
typedef struct GuimoVtableSlot {
    int16_t delta;
    int16_t index;
    void (*fn)(void *self);
} GuimoVtableSlot;

/* Named vtable symbols (replacing hardcoded 32-bit DOS addresses) */
extern const GuimoVtableSlot guimo_vtbl_1aecc[];
extern const GuimoVtableSlot guimo_vtbl_1d5e4[];
extern const GuimoVtableSlot guimo_vtbl_2b210[];
extern const GuimoVtableSlot guimo_vtbl_2b248[];
extern const GuimoVtableSlot guimo_vtbl_2e034[];
extern const GuimoVtableSlot guimo_vtbl_2e084[];
extern const GuimoVtableSlot guimo_vtbl_36fc8[];
extern const GuimoVtableSlot guimo_vtbl_36fe8[];
extern const GuimoVtableSlot guimo_vtbl_36ff8[];
extern const GuimoVtableSlot guimo_vtbl_37008[];
extern const GuimoVtableSlot guimo_vtbl_37038[];
extern const GuimoVtableSlot guimo_vtbl_37068[];
extern const GuimoVtableSlot guimo_vtbl_370a8[];
extern const GuimoVtableSlot guimo_vtbl_37128[];
extern const GuimoVtableSlot guimo_vtbl_371c8[];

/* Named string/message literals (replacing hardcoded 32-bit DOS .text addresses) */
extern const char guimo_str_nojoystick[]; /* 0x9134: "-nojoystick" */
extern const char guimo_msg_2b68c[];      /* 0x2b68c */
extern const char guimo_msg_2b699[];      /* 0x2b699 */
extern const char guimo_msg_2b6a7[];      /* 0x2b6a7 */
extern const char guimo_msg_36bb3[];      /* 0x36bb3 */
extern const char guimo_msg_36bba[];      /* 0x36bba */
extern const char guimo_msg_36bc8[];      /* 0x36bc8 */
extern const char guimo_msg_36bd6[];      /* 0x36bd6 */

#ifdef __cplusplus
}
#endif

#endif /* GUIMO_VTABLE_H */
