#include <cstdint>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Sprite::updateBlendFunc() (ELF 0x716ca0). Reads the premultiplied flag directly from the
// texture (ldrb [x0, #0x2c]) instead of calling the generated hasPremultipliedAlpha body, which indexes a Texture2D
// element.

namespace {

constexpr unsigned long kBlendFuncOffset = 0x324;
constexpr unsigned long kSetBlendFuncSlot = 0x4d0;
constexpr unsigned long kTexturePremultipliedOffset = 0x2c;

void update_blend_func(void *self) {
    auto *b = static_cast<unsigned char *>(self);
    auto *tex = *reinterpret_cast<unsigned char **>(b + 0x330);
    const bool premultiplied = tex != nullptr && tex[kTexturePremultipliedOffset] != 0;

    const void *blend_slot = premultiplied ? reinterpret_cast<const void *>(&PTR_ALPHA_PREMULTIPLIED_00bc2ee0)
                                           : reinterpret_cast<const void *>(&PTR_ALPHA_NON_PREMULTIPLIED_00bc3fd0);
    const std::uint64_t blend_value =
        *reinterpret_cast<std::uint64_t *>(lift_load(blend_slot, 0, 8));
    std::memcpy(b + kBlendFuncOffset, &blend_value, sizeof(blend_value));

    lift_icall(reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(self) + kSetBlendFuncSlot), self,
               premultiplied ? 1L : 0L);
}

constexpr unsigned long kModifyRGBOffset = 0x4b0;
constexpr unsigned long kUpdateColorSlot = 0x510;

// Sprite::setOpacityModifyRGB(bool) (ELF 0x716818).
void set_opacity_modify_rgb(void *self, bool value) {
    auto *b = static_cast<unsigned char *>(self);
    if (b[kModifyRGBOffset] == static_cast<unsigned char>(value)) {
        return;
    }
    b[kModifyRGBOffset] = static_cast<unsigned char>(value);
    lift_icall(reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(self) + kUpdateColorSlot), self);
}

}  // namespace

static lift_fn_register lift_reg_sprite_update_blend_func(0x716ca0UL,
                                                          reinterpret_cast<void *>(&update_blend_func));
static lift_fn_register lift_reg_sprite_set_opacity_modify_rgb(0x716818UL,
                                                               reinterpret_cast<void *>(&set_opacity_modify_rgb));
