#include <cstdlib>
#include <cstring>
#include <new>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Sprite::setTexture(Texture2D*) (ELF 0x715314). The shader state is chosen before the
// white-texture fallback, as in the original. The fallback builds a 2x2 white image on first use and caches it
// under "/cc_2x2_white_image".

namespace {

constexpr unsigned long kGetOrCreateWithTexture = 0x7727c8UL;
constexpr unsigned long kDirectorGetTextureCache = 0x73d55cUL;
constexpr unsigned long kTextureCacheGetTextureForKey = 0x7898f8UL;
constexpr unsigned long kTextureCacheAddImageWithImage = 0x7892a4UL;
constexpr unsigned long kImageInitWithRawData = 0x730ac0UL;
constexpr unsigned long kImageSize = 0x158;
constexpr unsigned long kDirectorOffset = 0x180;
constexpr unsigned long kTextureRetainedOffset = 0x330;
constexpr unsigned long kSpriteFlagOffset = 0x2d8;
constexpr unsigned long kSetGLProgramStateSlot = 0x300;
constexpr unsigned long kTextureChangedSlot = 0x600;
constexpr char kWhiteKey[] = "/cc_2x2_white_image";
constexpr unsigned long kWhiteKeyLength = sizeof(kWhiteKey) - 1;

unsigned char *bytes(void *p) {
    return reinterpret_cast<unsigned char *>(p);
}

void *vtable_slot(void *obj, unsigned long offset) {
    return reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(obj) + offset);
}

// The GOT slot points at a char* that holds the shader name, as in gl_program_cache.cpp.
lift_string *shader_name_blob() {
    static lift_string name = [] {
        lift_string s{};
        const char *text = *reinterpret_cast<char **>(*reinterpret_cast<void **>(&LIFT_DATA_AT(0xac1d38)));
        lift_string_assign(&s, text, std::strlen(text));
        return s;
    }();
    return &name;
}

// Ghidra decompile: the white-texture fallback runs only when tex is null, and the result replaces tex.
void *white_texture(void *director_owner) {
    void *cache = reinterpret_cast<void *>(lift_fcall(kDirectorGetTextureCache, director_owner));
    lift_string key{};
    lift_string_assign(&key, kWhiteKey, kWhiteKeyLength);
    void *tex = reinterpret_cast<void *>(lift_fcall(kTextureCacheGetTextureForKey, cache, &key));
    if (tex != nullptr) {
        return tex;
    }

    void *img = ::operator new(kImageSize, std::nothrow);
    if (img == nullptr) {
        std::abort();
    }
    cocos2d_Image_Image(reinterpret_cast<Image *>(img));
    lift_fcall(kImageInitWithRawData, img, &LIFT_DATA_AT(0xb14af4), 16L, 2, 2, 8, false);
    tex = reinterpret_cast<void *>(lift_fcall(kTextureCacheAddImageWithImage, cache, img, &key));
    cocos2d_Ref_release(reinterpret_cast<Ref *>(img));
    return tex;
}

void sprite_set_texture(void *self, void *tex) {
    unsigned char *b = bytes(self);
    void *state = reinterpret_cast<void *>(lift_fcall(kGetOrCreateWithTexture, shader_name_blob(), tex));
    lift_icall(vtable_slot(self, kSetGLProgramStateSlot), self, state);

    if (tex == nullptr) {
        tex = white_texture(*reinterpret_cast<void **>(b + kDirectorOffset));
    }

    void *old = *reinterpret_cast<void **>(b + kTextureRetainedOffset);
    if (*reinterpret_cast<long *>(b + kSpriteFlagOffset) == 0 && old != tex) {
        if (tex != nullptr) {
            cocos2d_Ref_retain(reinterpret_cast<Ref *>(tex));
        }
        if (old != nullptr) {
            cocos2d_Ref_release(reinterpret_cast<Ref *>(old));
        }
        *reinterpret_cast<void **>(b + kTextureRetainedOffset) = tex;
        lift_icall(vtable_slot(self, kTextureChangedSlot), self);
    }
}

}  // namespace

static lift_fn_register lift_reg_sprite_set_texture(0x715314UL, reinterpret_cast<void *>(&sprite_set_texture));

static void *sprite_get_texture(void *self) {
    return *reinterpret_cast<void **>(static_cast<unsigned char *>(self) + kTextureRetainedOffset);
}

static lift_fn_register lift_reg_sprite_get_texture(0x71550cUL, reinterpret_cast<void *>(&sprite_get_texture));
