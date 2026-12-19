#include <cstdint>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Director::setViewport (ELF 0x73d59c). When the GL view at +0xf0 is set, it calls the view's
// vtable slot +0xb8 with (0, 0, width, height), where width and height are the floats at +0x180 and +0x184.

namespace {

constexpr unsigned long kOpenGLView = 0xf0;
constexpr unsigned long kViewWidth = 0x180;
constexpr unsigned long kViewHeight = 0x184;

}  // namespace

void cocos2d_Director_setViewport(Director *self) {
    unsigned char *base = reinterpret_cast<unsigned char *>(self);
    void *view = *reinterpret_cast<void **>(base + kOpenGLView);
    if (view == nullptr) {
        return;
    }
    float width = *reinterpret_cast<float *>(base + kViewWidth);
    float height = *reinterpret_cast<float *>(base + kViewHeight);
    std::uint64_t vptr = *reinterpret_cast<std::uint64_t *>(view);
    lift_icall(reinterpret_cast<void *>(vptr + 0xb8), view, 0.0f, 0.0f, width, height);
}

static lift_fn_register lift_reg_director_set_viewport(0x73d59cUL,
                                                       reinterpret_cast<void *>(&cocos2d_Director_setViewport));
