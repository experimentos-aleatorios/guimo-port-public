#include <stdint.h>
extern unsigned char g_1aecc[];
/* Readable reconstruction of the 0x31e28 row.
 * The routine takes a state pointer in the first argument, writes a fixed
 * tag into a field at byte offset 0x1bc, then forwards both arguments to
 * an external helper. */
struct row_state {
    char opaque[0x1bc];
    int tag;
};

extern void g_1add0(void *state, void *arg);

void t_31e28(struct row_state *state, void *arg)
{
    state->tag = (void *)g_1aecc;
    g_1add0(state, arg);
}
