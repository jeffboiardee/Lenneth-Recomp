#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// GLView::pollEvents (vaddr 0x72d568) and GLViewImpl::swapBuffers (vaddr 0x5f4088) are both a bare `ret` in
// libMyGame.so. They are reached only through the GLView vtable (+0x40 and +0x20 slots in
// Director::drawScene), so the reachable-set extraction never generated them. These no-op ports are exact.
// The actual presentation is done by the host's EGL/ANGLE context, outside this port.

namespace {

void glview_poll_events(void *self) {
    (void)self;
}

void glview_swap_buffers(void *self) {
    (void)self;
}

}  // namespace

static lift_fn_register lift_reg_glview_poll_events(0x72d568UL, reinterpret_cast<void *>(&glview_poll_events));
static lift_fn_register lift_reg_glview_swap_buffers(0x5f4088UL, reinterpret_cast<void *>(&glview_swap_buffers));
