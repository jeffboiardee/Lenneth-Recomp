#include <cstdint>
#include <cstring>
#include <string>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of cocos2d::Sprite::create(std::string const&) (0x714668) and
// cocos2d::Sprite::initWithFile(std::string const&) (0x714ae4). Virtual calls use the raw slots from the
// disassembly, through vtable_slot. The content size is computed inline, as in sprite_init_with_texture_port.cpp.

std::string lift_string_to_std(const void *blob);

namespace {

constexpr std::uint64_t kDeletingDtorSlot = 0x8;
constexpr std::uint64_t kInitWithTextureRectSlot = 0x5c8;
constexpr std::uint64_t kInitWithFileSlot = 0x5e8;
constexpr unsigned long kSpriteSize = 0x4e0;
constexpr unsigned long kDirectorOffset = 0x180;
constexpr unsigned long kNameOffset = 0x4b8;
constexpr unsigned long kFlagOffset = 0x4d0;

unsigned char *bytes(void *p) {
    return reinterpret_cast<unsigned char *>(p);
}

void *vtable_slot(void *obj, std::uint64_t offset) {
    return reinterpret_cast<void *>(*reinterpret_cast<std::uint64_t *>(obj) + offset);
}

// The zero Rect pointer is read through lift_load, as in sprite_init_with_texture_port.cpp.
const void *zero_rect() {
    return reinterpret_cast<const void *>(lift_load(&LIFT_DATA_AT(0xabff08), 0, 8));
}

// Content size of a texture: pixel size divided by the Director zoom (+0x188). Writes width and height to out.
void texture_content_size(void *texture, float *out) {
    const auto *director = bytes(reinterpret_cast<void *>(lift_fcall(0x73b614UL)));
    const float zoom = *reinterpret_cast<const float *>(director + 0x188);
    out[0] = *reinterpret_cast<const float *>(bytes(texture) + 0x24) / zoom;
    out[1] = *reinterpret_cast<const float *>(bytes(texture) + 0x28) / zoom;
}

// Sprite::initWithFile, 0x714ae4.
long sprite_init_with_file(void *self, const void *name) {
    const std::string file = lift_string_to_std(name);
    if (file.empty()) {
        return 0;
    }

    // The name may already be the stored string, in which case the binary skips the assign.
    auto *stored = reinterpret_cast<lift_string *>(bytes(self) + kNameOffset);
    if (static_cast<const void *>(stored) != name) {
        lift_string_assign(stored, file.data(), file.size());
    }
    *reinterpret_cast<std::int32_t *>(bytes(self) + kFlagOffset) = 0;

    void *director = *reinterpret_cast<void **>(bytes(self) + kDirectorOffset);
    void *cache = reinterpret_cast<void *>(lift_fcall(0x73d55cUL, director));
    void *texture = reinterpret_cast<void *>(lift_fcall(0x788e9cUL, cache, name));
    if (texture == nullptr) {
        return 0;
    }

    unsigned char rect[16];
    std::memcpy(rect, zero_rect(), sizeof rect);
    texture_content_size(texture, reinterpret_cast<float *>(rect + 8));
    return lift_icall(vtable_slot(self, kInitWithTextureRectSlot), self, texture, rect) & 1;
}

// Sprite::create(std::string const&), 0x714668. Returns an autoreleased sprite, or null on failure.
void *sprite_create(const void *name) {
    auto *sprite = bytes(operator_new__(kSpriteSize, reinterpret_cast<nothrow_t *>(&PTR_nothrow_00bc58f0)));
    if (sprite == nullptr) {
        return nullptr;
    }
    lift_fcall(0x714fa0UL, sprite);
    if (lift_icall(vtable_slot(sprite, kInitWithFileSlot), sprite, name) & 1) {
        cocos2d_Ref_autorelease(reinterpret_cast<Ref *>(sprite));
        return sprite;
    }
    lift_icall(vtable_slot(sprite, kDeletingDtorSlot), sprite);
    return nullptr;
}

// Sprite::create(), 0x714974. The zero-argument overload: default-construct, init(), autorelease.
void *sprite_create_default() {
    auto *sprite = bytes(operator_new__(kSpriteSize, reinterpret_cast<nothrow_t *>(&PTR_nothrow_00bc58f0)));
    if (sprite == nullptr) {
        return nullptr;
    }
    lift_fcall(0x714fa0UL, sprite);
    if (lift_fcall(0x714a00UL, sprite) & 1) {
        cocos2d_Ref_autorelease(reinterpret_cast<Ref *>(sprite));
        return sprite;
    }
    lift_icall(vtable_slot(sprite, kDeletingDtorSlot), sprite);
    return nullptr;
}

}  // namespace

static lift_fn_register lift_reg_sprite_create_default(0x714974UL, reinterpret_cast<void *>(&sprite_create_default));
static lift_fn_register lift_reg_sprite_create_string(0x714668UL, reinterpret_cast<void *>(&sprite_create));
static lift_fn_register lift_reg_sprite_init_with_file(0x714ae4UL, reinterpret_cast<void *>(&sprite_init_with_file));
