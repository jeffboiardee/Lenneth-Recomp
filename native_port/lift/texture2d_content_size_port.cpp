// Hand port of cocos2d::Texture2D::getContentSize() const (ELF 0x782384): the pixel size (+0x24/+0x28) divided by the
// Director's content scale factor (+0x188). Size is two floats, returned in s0/s1 on arm64, which a struct return
// reproduces; Ghidra decompiled it as an sret body with no `this`, so the generated 0x882384.c is excluded.
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace {

struct SizeValue {
    float width;
    float height;
};

SizeValue texture2d_get_content_size(const unsigned char *self) {
    auto *director = reinterpret_cast<const unsigned char *>(cocos2d_Director_getInstance());
    float scale = *reinterpret_cast<const float *>(director + 0x188);
    return {*reinterpret_cast<const float *>(self + 0x24) / scale, *reinterpret_cast<const float *>(self + 0x28) / scale};
}

}  // namespace

static lift_fn_register lift_reg_texture2d_get_content_size(0x782384UL, reinterpret_cast<void *>(&texture2d_get_content_size));
