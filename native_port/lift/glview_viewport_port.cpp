#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

extern "C" void glScissor(int x, int y, int width, int height);

// Hand ports of cocos2d::GLView::setViewPortInPoints (Ghidra 0x82d8a0, vaddr 0x72d8a0),
// cocos2d::GLView::setScissorInPoints (Ghidra 0x82d910, vaddr 0x72d910), and
// cocos2d::experimental::Camera::setDefaultViewport (Ghidra 0x87d1b4, vaddr 0x7bd1b4).
// Offsets: GLView +0x1c = viewport origin, +0x48 = scale. The float math matches the disassembly.
namespace {

// Camera::_defaultViewport (ELF symbol at 0xc8a1c0), which Camera::applyViewport reads when no FBO is set.
constexpr unsigned long kDefaultViewportVaddr = 0xc8a1c0;

void camera_set_default_viewport(const float *vp) {
    std::memcpy(&LIFT_DATA_AT(kDefaultViewportVaddr), vp, 4 * sizeof(float));
}

}  // namespace

void cocos2d_GLView_setViewPortInPoints(GLView *self, float x, float y, float w, float h) {
    const float *scale = reinterpret_cast<const float *>(reinterpret_cast<unsigned char *>(self) + 0x48);
    const float *origin = reinterpret_cast<const float *>(reinterpret_cast<unsigned char *>(self) + 0x1c);
    float vp[4] = {x * scale[0] + origin[0], y * scale[1] + origin[1], w * scale[0], h * scale[1]};
    camera_set_default_viewport(vp);
}

void cocos2d_GLView_setScissorInPoints(GLView *self, float x, float y, float w, float h) {
    const float *scale = reinterpret_cast<const float *>(reinterpret_cast<unsigned char *>(self) + 0x48);
    const float *origin = reinterpret_cast<const float *>(reinterpret_cast<unsigned char *>(self) + 0x1c);
    glScissor(static_cast<int>(x * scale[0] + origin[0]), static_cast<int>(y * scale[1] + origin[1]),
              static_cast<int>(w * scale[0]), static_cast<int>(h * scale[1]));
}

static lift_fn_register lift_reg_glview_set_viewport_in_points(
    0x72d8a0UL, reinterpret_cast<void *>(&cocos2d_GLView_setViewPortInPoints));
static lift_fn_register lift_reg_glview_set_scissor_in_points(
    0x72d910UL, reinterpret_cast<void *>(&cocos2d_GLView_setScissorInPoints));
static lift_fn_register lift_reg_camera_set_default_viewport(
    0x7bd1b4UL, reinterpret_cast<void *>(&camera_set_default_viewport));
