#include <cstring>

#include "native_port/lift/fn_table.h"

// Hand ports of trivially-copyable cocos2d value-type helpers the ss:: runtime calls:
//   Mat4::Mat4(Mat4 const&)             0x732778   Mat4::Mat4(float const*) 0x732750   (64-byte copies)
//   Rect::Rect(float, float, float, float) 0x732340   Rect::operator=(Rect const&) 0x732370  Rect::Rect(Rect const&) 0x732360
//   Color4B::Color4B(r, g, b, a) 0x76009c
// The generated bodies for these are value-type constructors Ghidra cannot type. Lifted callers reach them through
// the overloads declared at the end of engine_stubs.h (hand-added), which forward to these registrations.

namespace {

void mat4_copy(void *self, const void *src) { std::memcpy(self, src, 64); }

void rect_ctor4(void *self, float x, float y, float width, float height) {
    float v[4] = {x, y, width, height};
    std::memcpy(self, v, sizeof v);
}

void rect_copy(void *self, const void *other) { std::memcpy(self, other, 16); }

void color4b_ctor(void *self, unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    unsigned char v[4] = {r, g, b, a};
    std::memcpy(self, v, sizeof v);
}

void *rect_assign(void *self, const void *other) {
    std::memcpy(self, other, 16);
    return self;
}

// Mat4::Mat4(Mat4 const&) 0x732778 is registered by mat4_copy_ctor_port.cpp.
lift_fn_register lift_reg_mat4_float_ctor(0x732750UL, reinterpret_cast<void *>(&mat4_copy));
lift_fn_register lift_reg_rect_ctor4(0x732340UL, reinterpret_cast<void *>(&rect_ctor4));
lift_fn_register lift_reg_rect_assign(0x732370UL, reinterpret_cast<void *>(&rect_assign));
// Rect::Rect(Rect const&) 0x732360 is registered by cocos2d_geometry_port.cpp.
lift_fn_register lift_reg_color4b_ctor(0x76009cUL, reinterpret_cast<void *>(&color4b_ctor));

}  // namespace
