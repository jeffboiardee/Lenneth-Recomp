#include <cstdint>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Leaf helpers used by Sprite::create and initWithFile: Rect copy ctor (0x732360), Size::operator= (0x73227c),
// and Director::getTextureCache (0x73d55c, reads the pointer at +0xf8).

namespace {

// cocos2d::Rect copy ctor: copies the 16-byte Rect (origin and size floats) from src into self.
void rect_copy_ctor(void *self, const void *src) {
    std::memcpy(self, src, 16);
}

// cocos2d::Size::operator=(Size const&): copies the 8-byte Size (width and height floats).
void size_assign(void *self, const void *src) {
    std::memcpy(self, src, 8);
}

void *director_get_texture_cache(void *self) {
    return *reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(self) + 0xf8);
}

}  // namespace

static lift_fn_register lift_reg_rect_copy_ctor(0x732360UL, reinterpret_cast<void *>(&rect_copy_ctor));
static lift_fn_register lift_reg_size_assign(0x73227cUL, reinterpret_cast<void *>(&size_assign));
static lift_fn_register lift_reg_director_get_texture_cache(0x73d55cUL,
                                                            reinterpret_cast<void *>(&director_get_texture_cache));
