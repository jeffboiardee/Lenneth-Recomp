#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of cocos2d::Node::init (0x6fe798), Sprite::initWithTexture(Texture2D*) (0x714a2c),
// Sprite::initWithTexture(Texture2D*, Rect const&) (0x714ad4), and Sprite::initWithTexture(Texture2D*, Rect const&, bool)
// (0x714e30). Virtual calls use the raw slots from the disassembly, through vtable_slot.
// Divergence: the content size is computed inline (texture size divided by Director zoom at +0x188), because the
// generated Texture2D::getContentSize (0x782384) has no usable argument convention.

namespace {

constexpr std::uint64_t kSetDirtySlot = 0x5a0;
constexpr std::uint64_t kSetAnchorPointSlot = 0x138;
constexpr std::uint64_t kSetTextureSlot = 0x530;
constexpr std::uint64_t kSetTextureRectSlot = 0x548;
constexpr std::uint64_t kSlot520 = 0x520;
constexpr std::uint64_t kInitWithTextureRectBoolSlot = 0x5d0;

unsigned char *bytes(void *p) {
    return reinterpret_cast<unsigned char *>(p);
}

void *vtable_slot(void *obj, std::uint64_t offset) {
    return reinterpret_cast<void *>(*reinterpret_cast<std::uint64_t *>(obj) + offset);
}

void put64(void *base, unsigned long off, std::uint64_t value) {
    std::memcpy(bytes(base) + off, &value, 8);
}

void put32(void *base, unsigned long off, std::int32_t value) {
    std::memcpy(bytes(base) + off, &value, 4);
}

// The zero Rect pointer and the data-image constants are read through lift_load, as in sprite_ctor_port.cpp.
const void *zero_rect() {
    return reinterpret_cast<const void *>(lift_load(&LIFT_DATA_AT(0xabff08), 0, 8));
}

// Node::init, 0x6fe798. Always succeeds.
bool node_init(void *) {
    return true;
}

// Content size of a texture: pixel size divided by the Director zoom (+0x188). Writes width and height to out.
void texture_content_size(void *texture, float *out) {
    const auto *director = reinterpret_cast<const unsigned char *>(lift_fcall(0x73b614UL));
    const float zoom = *reinterpret_cast<const float *>(director + 0x188);
    out[0] = *reinterpret_cast<const float *>(bytes(texture) + 0x24) / zoom;
    out[1] = *reinterpret_cast<const float *>(bytes(texture) + 0x28) / zoom;
}

// Tail shared by the success and failure paths of initWithTexture: sets the dirty byte and calls setDirty(true).
int finish_init(void *self, int ok) {
    bytes(self)[0x2e1] = 1;
    lift_icall(vtable_slot(self, kSetDirtySlot), self, 1);
    return ok;
}

// Sprite::initWithTexture(Texture2D*, Rect const&, bool), 0x714e30.
int sprite_init_with_texture_rect_bool(void *self, void *texture, void *rect, int rotated) {
    if (!node_init(self)) {
        return finish_init(self, 0);
    }
    put64(self, 0x2d8, 0);
    bytes(self)[0x2e1] = 0;
    lift_icall(vtable_slot(self, kSetDirtySlot), self, 0);
    bytes(self)[0x4b0] = 1;
    std::memset(bytes(self) + 0x4b1, 0, 2);
    const auto *shared = reinterpret_cast<const std::uint64_t *>(lift_load(&LIFT_DATA_AT(0xac2ee0), 0, 8));
    put64(self, 0x324, *shared);

    const float anchor[2] = {0.5f, 0.5f};
    lift_icall(vtable_slot(self, kSetAnchorPointSlot), self, anchor);

    std::memset(bytes(self) + 0x3ec, 0, 16);
    std::memset(bytes(self) + 0x404, 0, 96);
    const auto *counter = reinterpret_cast<const std::int32_t *>(lift_load(&LIFT_DATA_AT(0xac3b88), 0, 8));
    const std::int32_t value = *counter;
    put32(self, 0x410, value);
    put32(self, 0x428, value);
    put32(self, 0x440, value);
    put32(self, 0x458, value);

    lift_icall(vtable_slot(self, kSetTextureSlot), self, texture);
    lift_icall(vtable_slot(self, kSetTextureRectSlot), self, rect, rotated & 1, bytes(rect) + 8);
    lift_icall(vtable_slot(self, kSlot520), self, 0L);
    return finish_init(self, 1);
}

// Sprite::initWithTexture(Texture2D*, Rect const&), 0x714ad4. Forwards to the four-argument form with rotated = false.
int sprite_init_with_texture_rect(void *self, void *texture, void *rect) {
    return static_cast<int>(lift_icall(vtable_slot(self, kInitWithTextureRectBoolSlot), self, texture, rect, 0) & 1);
}

// Sprite::initWithTexture(Texture2D*), 0x714a2c. Uses the zero Rect, sized to the texture when one is given.
int sprite_init_with_texture(void *self, void *texture) {
    std::uint8_t rect[16];
    std::memcpy(rect, zero_rect(), 16);
    if (texture != nullptr) {
        float size[2];
        texture_content_size(texture, size);
        std::memcpy(rect + 8, size, 8);
    }
    return static_cast<int>(lift_icall(vtable_slot(self, kInitWithTextureRectBoolSlot), self, texture, rect, 0) & 1);
}

}  // namespace

static lift_fn_register lift_reg_node_init(0x6fe798UL, reinterpret_cast<void *>(&node_init));
static lift_fn_register lift_reg_sprite_init_with_texture(0x714a2cUL, reinterpret_cast<void *>(&sprite_init_with_texture));
static lift_fn_register lift_reg_sprite_init_with_texture_rect(0x714ad4UL,
                                                               reinterpret_cast<void *>(&sprite_init_with_texture_rect));
static lift_fn_register lift_reg_sprite_init_with_texture_rect_bool(
    0x714e30UL, reinterpret_cast<void *>(&sprite_init_with_texture_rect_bool));
