#include <stdint.h>
extern unsigned char g_1aecc[];
/* t_351e8: set a status field, then invoke the shared handler with the
 * object and a caller-supplied value.  Frameless cdecl, pinned toolchain. */

extern void g_1add0(void *object, void *arg);

struct gate_state {
    char reserved[0x1bc];
    int  status;
};

void t_351e8(struct gate_state *state, void *arg)
{
    state->status = (uintptr_t)g_1aecc;
    g_1add0(state, arg);
}
