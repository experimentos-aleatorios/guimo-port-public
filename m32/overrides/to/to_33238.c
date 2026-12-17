#include <stdint.h>
extern unsigned char g_1aecc[];
/* Reconstruction of row 0x33238: store a constant into a struct field,
 * then call the notification helper with (object, value). */
struct row_object {
    char before_field[0x1bc];
    unsigned int field;
};

extern void g_1add0(void *object, void *value);

void t_33238(struct row_object *object, void *value)
{
    object->field = (uintptr_t)g_1aecc;
    g_1add0(object, value);
}
