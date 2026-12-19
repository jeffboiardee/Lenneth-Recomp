#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of cocos2d::Texture2D::setAlphaTexture (0x785ac8) and the name check in
// cocos2d::TextureCache::parseNinePatchImage (0x788d54) and NinePatchImageParser::isNinePatchImage (0x73737c).
//
// The nine-patch branch is not ported. It only runs for names ending in ".9.png", and the shipped assets
// contain none, so that branch aborts with a message instead of silently skipping the cap inset.

namespace {

constexpr unsigned long kAlphaTextureOffset = 0x68;
constexpr unsigned long kAlphaFlagOffset = 0x2c;
constexpr char kNinePatchSuffix[] = ".9.png";
constexpr unsigned long kNinePatchSuffixLength = sizeof kNinePatchSuffix - 1;

unsigned char *bytes(void *p) {
    return reinterpret_cast<unsigned char *>(p);
}

// Texture2D::setAlphaTexture. A null alpha texture is ignored.
void texture2d_set_alpha_texture(void *self, void *alpha) {
    if (alpha == nullptr) {
        return;
    }
    *reinterpret_cast<void **>(bytes(self) + kAlphaTextureOffset) = alpha;
    cocos2d_Ref_retain(reinterpret_cast<Ref *>(alpha));
    bytes(self)[kAlphaFlagOffset] = 1;
}

// std::string (libc++ NDK layout) suffix check. The string blob is read in place.
bool name_ends_with_nine_patch(const void *name) {
    const unsigned char *blob = bytes(const_cast<void *>(name));
    const bool is_long = (blob[0] & 1) != 0;
    const unsigned long size = is_long ? *reinterpret_cast<const std::uint64_t *>(blob + 8) : (blob[0] >> 1);
    if (size < 7) {
        return false;
    }
    const unsigned char *data = is_long ? *reinterpret_cast<unsigned char *const *>(blob + 16) : blob + 1;
    return std::memcmp(data + size - kNinePatchSuffixLength, kNinePatchSuffix, kNinePatchSuffixLength) == 0;
}

// TextureCache::parseNinePatchImage(image, texture, name). Only the name check is reachable with the shipped assets.
void texture_cache_parse_nine_patch_image(void *, void *, void *, const void *name) {
    if (!name_ends_with_nine_patch(name)) {
        return;
    }
    std::fprintf(stderr, "[valkyrie] nine-patch image encountered but the parser is not ported\n");
    std::abort();
}

}  // namespace

static lift_fn_register lift_reg_texture2d_set_alpha_texture(0x785ac8UL,
                                                             reinterpret_cast<void *>(&texture2d_set_alpha_texture));
static lift_fn_register lift_reg_texture_cache_parse_nine_patch_image(
    0x788d54UL, reinterpret_cast<void *>(&texture_cache_parse_nine_patch_image));
