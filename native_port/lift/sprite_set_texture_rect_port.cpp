#include <cstdint>
#include <cstring>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Sprite::setTextureRect(Rect const&, bool, Size const&) (ELF 0x715530). The offset and
// geometry math is reproduced in float, as in the original.

namespace {

constexpr unsigned long kSetContentSizeSlot = 0x150;
constexpr unsigned long kSetTextureRectSlot = 0x550;
constexpr unsigned long kSetVirtualTextureRectSlot = 0x548;
constexpr unsigned long kSetRectSlot = 0x5f8;
constexpr unsigned long kSetFlagSlot = 0x5a0;
constexpr unsigned long kPolygonInfoOffset = 0x468;
constexpr unsigned long kQuadOffset = 0x404;
constexpr unsigned long kRotatedOffset = 0x3e8;
constexpr unsigned long kFlipXOffset = 0x4b1;
constexpr unsigned long kFlipYOffset = 0x4b2;
constexpr unsigned long kOwnerOffset = 0x2d8;

void *vtable_slot(void *obj, unsigned long offset) {
    return reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(obj) + offset);
}

template <typename T>
T &field(void *base, unsigned long offset) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + offset);
}

void sprite_set_vertex_rect(void *self, const void *rect) {
    std::memcpy(static_cast<unsigned char *>(self) + 0x3d8, rect, 16);
}

// Sprite::setTextureCoords(Rect const&) (ELF 0x81565c). Rect is {x, y, w, h} floats.
void sprite_set_texture_coords(void *self, const float *rect) {
    void *texture = field<long>(self, kOwnerOffset) == 0
                        ? reinterpret_cast<void *>(field<long>(self, 0x330))
                        : reinterpret_cast<void *>(lift_fcall(0x7866b0UL, field<long>(self, 0x2c8)));
    if (texture == nullptr) {
        return;
    }

    const float scale = field<float>(reinterpret_cast<void *>(lift_fcall(0x73b614UL)), 0x188);
    const float x0 = rect[0] * scale;
    const float y0 = rect[1] * scale;
    const float w0 = rect[2] * scale;
    const float h0 = rect[3] * scale;

    const float pixelsWide = static_cast<float>(field<int>(texture, 0x10));
    const float pixelsHigh = static_cast<float>(field<int>(texture, 0x14));

    const bool rotated = field<unsigned char>(self, kRotatedOffset) != 0;
    const bool flipX = field<unsigned char>(self, kFlipXOffset) != 0;
    const bool flipY = field<unsigned char>(self, kFlipYOffset) != 0;

    float f9, f8, f11, f10, f12, f6, f7, f5;
    if (!rotated) {
        const float offX = static_cast<float>(static_cast<int>(field<float>(self, 0x3f4)));
        const float offY = static_cast<float>(static_cast<int>(field<float>(self, 0x3f8)));
        const float a = (x0 + offX) / pixelsWide;
        const float b = (x0 + w0 + offX) / pixelsWide;
        const float c = (y0 + offY) / pixelsHigh;
        const float d = (y0 + h0 + offY) / pixelsHigh;
        f9 = a;
        f8 = b;
        if (flipX) {
            f8 = a;
            f9 = b;
        }
        f11 = d;
        f10 = c;
        if (flipY) {
            f11 = c;
            f10 = d;
        }
        f12 = f11;
        f6 = f9;
        f7 = f8;
        f5 = f10;
    } else {
        const float p = (x0 + h0) / pixelsWide;
        const float q = (y0 + w0) / pixelsHigh;
        f12 = q;
        f11 = y0 / pixelsHigh;
        if (flipX) {
            f12 = f11;
            f11 = q;
        }
        f6 = p;
        f9 = x0 / pixelsWide;
        if (flipY) {
            f6 = f9;
            f9 = p;
        }
        f8 = f9;
        f10 = f11;
        f7 = f6;
        f5 = f12;
    }

    field<float>(self, 0x42c) = f9;
    field<float>(self, 0x430) = f11;
    field<float>(self, 0x45c) = f8;
    field<float>(self, 0x460) = f12;
    field<float>(self, 0x414) = f6;
    field<float>(self, 0x418) = f10;
    field<float>(self, 0x444) = f7;
    field<float>(self, 0x448) = f5;
}

void sprite_set_texture_rect(void *self, void *rect, bool rotated, void *size) {
    field<unsigned char>(self, kRotatedOffset) = rotated ? 1 : 0;
    lift_icall(vtable_slot(self, kSetContentSizeSlot), self, size);
    lift_icall(vtable_slot(self, kSetTextureRectSlot), self, rect);
    lift_icall(vtable_slot(self, kSetRectSlot), self, rect);

    float x = field<float>(self, 0x3fc);
    if (field<unsigned char>(self, kFlipXOffset) != 0) {
        x = -x;
    }
    float y = field<float>(self, 0x400);
    if (field<unsigned char>(self, kFlipYOffset) != 0) {
        y = -y;
    }
    x = x + (field<float>(self, 0x68) - field<float>(self, 0x3e0)) * 0.5f;
    y = y + (field<float>(self, 0x6c) - field<float>(self, 0x3e4)) * 0.5f;
    field<float>(self, 0x3ec) = x;
    field<float>(self, 0x3f0) = y;

    if (field<long>(self, kOwnerOffset) == 0) {
        x = x + 0.0f;
        y = y + 0.0f;
        const float right = field<float>(self, 0x3e0) + x;
        const float top = field<float>(self, 0x3e4) + y;
        field<std::uint32_t>(self, 0x424) = 0;
        field<std::uint32_t>(self, 0x454) = 0;
        field<std::uint32_t>(self, 0x40c) = 0;
        field<float>(self, 0x41c) = x;
        field<float>(self, 0x420) = y;
        field<float>(self, 0x450) = y;
        field<float>(self, 0x404) = x;
        field<float>(self, 0x44c) = right;
        field<float>(self, 0x408) = top;
        field<float>(self, 0x434) = right;
        field<float>(self, 0x438) = top;
        field<std::uint32_t>(self, 0x43c) = 0;
    } else {
        lift_icall(vtable_slot(self, kSetFlagSlot), self, 1L);
    }

    lift_fcall(0x7212b0UL, static_cast<unsigned char *>(self) + kPolygonInfoOffset,
               static_cast<unsigned char *>(self) + kQuadOffset);
}

}  // namespace

// Sprite::setTextureRect(Rect const&) (ELF 0x71551c). Forwards to the virtual overload with rotated = false and
// the rect's size as the untrimmed size.
static void sprite_set_texture_rect_default(void *self, void *rect) {
    lift_icall(vtable_slot(self, kSetVirtualTextureRectSlot), self, rect, 0L,
               static_cast<unsigned char *>(rect) + 8);
}

// Sprite::setVertexRect(Rect const&) (ELF 0x715654). Rect is a trivially copyable 16-byte struct.
static lift_fn_register lift_reg_sprite_set_texture_rect(0x715530UL,
                                                         reinterpret_cast<void *>(&sprite_set_texture_rect));
static lift_fn_register lift_reg_sprite_set_texture_rect_default(
    0x71551cUL, reinterpret_cast<void *>(&sprite_set_texture_rect_default));
static lift_fn_register lift_reg_sprite_set_vertex_rect(0x715654UL, reinterpret_cast<void *>(&sprite_set_vertex_rect));
static lift_fn_register lift_reg_sprite_set_texture_coords(0x71565cUL,
                                                           reinterpret_cast<void *>(&sprite_set_texture_coords));
