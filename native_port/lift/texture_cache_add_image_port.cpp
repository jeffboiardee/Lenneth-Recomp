#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <new>
#include <string>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/ndk_umap.h"

// fullPathForFilename (FileUtils slot 0x40) with host strings: its table entry takes the game's layout
// (file_utils_path_port.cpp), so host code calls the host port by name.
std::string valkyrie_file_utils_full_path(const void *self, const std::string &filename);

// Hand ports of cocos2d::TextureCache::addImage(std::string const&) (0x788e9c) and the
// cocos2d::Image destructors (D2 0x72e7f8, D0 0x72e89c).
//
// The TextureCache map at this+0x130 is a libc++ unordered_map<std::string, void*> mirrored by ndk_umap.
// The initWithImage and findVolotileTexture bodies are reached through the PTR slots, so they are called
// through lift_resolve with typed signatures.

std::string lift_string_to_std(const void *blob);

namespace {

constexpr unsigned long kFileUtilsGetInstance = 0x2c0320UL;
constexpr unsigned long kFullPathSlot = 0x40;
constexpr unsigned long kIsFileExistSlot = 0xf0;
constexpr unsigned long kImageCtor = 0x2b62a0UL;
constexpr unsigned long kImageInitWithImageFile = 0x72e8c0UL;
constexpr unsigned long kTextureCtor = 0x2d0070UL;
constexpr unsigned long kRefRelease = 0x2c5d10UL;
constexpr unsigned long kRefDtor = 0x2d5810UL;
constexpr unsigned long kSetAlphaTexture = 0x785ac8UL;
constexpr unsigned long kParseNinePatchImage = 0x788d54UL;
constexpr unsigned long kFindVolotileTexture = 0x78a298UL;
constexpr unsigned long kImageSize = 0x158;
constexpr unsigned long kTextureSize = 0x70;
constexpr unsigned long kTableOffset = 0x130;
constexpr unsigned long kImageFormatOffset = 0x2c;
constexpr unsigned long kAlphaFormat = 5;

using InitWithImageFn = bool (*)(void *, void *);
using FindVolotileFn = void *(*)(void *);
using FullPathFn = std::string (*)(const void *, const std::string &);
using IsFileExistFn = bool (*)(const void *, const std::string &);

unsigned char *bytes(void *p) {
    return reinterpret_cast<unsigned char *>(p);
}

// Vtables in the data image hold original vaddrs, so the stored value must be resolved to a host function.
void *vtable_slot_fn(void *obj, unsigned long offset) {
    auto *vt = *reinterpret_cast<unsigned char **>(obj);
    return lift_resolve(*reinterpret_cast<unsigned long *>(vt + offset));
}

void *data_pointer(unsigned long data_vaddr) {
    return reinterpret_cast<void *>(lift_load(&LIFT_DATA_AT(data_vaddr), 0, 8));
}

// Resolves a PTR slot in the data image to the host function at the original vaddr it holds.
void *resolve_ptr_slot(unsigned long data_vaddr) {
    return lift_resolve(lift_load(&LIFT_DATA_AT(data_vaddr), 0, 8));
}

ndk_umap::Table *cache_table(void *self) {
    return reinterpret_cast<ndk_umap::Table *>(bytes(self) + kTableOffset);
}

// Image::~Image (D2). Frees the mipmap or single data buffer and the cached path, then runs Ref::~Ref.
void image_dtor_d2(void *self) {
    unsigned char *b = bytes(self);
    *reinterpret_cast<std::uintptr_t *>(self) = reinterpret_cast<std::uintptr_t>(data_pointer(0xac07a8)) + 0x10;
    if (b[0x28] != 0) {
        const int count = *reinterpret_cast<int *>(b + 0x138);
        for (int i = 0; i < count; ++i) {
            void **slot = reinterpret_cast<void **>(b + 0x38 + 16 * i);
            if (*slot) {
                ::operator delete[](*slot);
                *slot = nullptr;
            }
        }
    } else {
        void **data = reinterpret_cast<void **>(b + 0x10);
        if (*data) {
            std::free(*data);
            *data = nullptr;
        }
    }
    if (b[0x140] & 1) {
        ::operator delete(*reinterpret_cast<void **>(b + 0x150));
    }
    lift_fcall(kRefDtor, self);
}

void image_dtor_d0(void *self) {
    image_dtor_d2(self);
    ::operator delete(self);
}

// TextureCache::addImage(std::string const&). Returns the Texture2D* for name, or null on failure.
void *texture_cache_add_image(void *self, const void *name) {
    void *fileUtils = reinterpret_cast<void *>(lift_fcall(kFileUtilsGetInstance));
    const std::string host_name = lift_string_to_std(name);
    const std::string fullpath = valkyrie_file_utils_full_path(fileUtils, host_name);
    if (fullpath.empty()) {
        return nullptr;
    }

    ndk_umap::Table *table = cache_table(self);
    if (auto *node = ndk_umap::find<std::string, void *>(table, fullpath, ndk_umap::hash_of(fullpath))) {
        if (node->value) {
            return node->value;
        }
    }

    lift_string fullpath_blob{};
    lift_string_assign(&fullpath_blob, fullpath.data(), fullpath.size());

    void *img = ::operator new(kImageSize, std::nothrow);
    if (!img) {
        return nullptr;
    }
    lift_fcall(kImageCtor, img);
    if (!lift_fcall(kImageInitWithImageFile, img, &fullpath_blob)) {
        lift_fcall(kRefRelease, img);
        return nullptr;
    }

    void *tex = ::operator new(kTextureSize, std::nothrow);
    if (!tex) {
        lift_fcall(kRefRelease, img);
        return nullptr;
    }
    lift_fcall(kTextureCtor, tex);
    if (!reinterpret_cast<InitWithImageFn>(resolve_ptr_slot(0xaba900))(tex, img)) {
        lift_fcall(kRefRelease, tex);
        lift_fcall(kRefRelease, img);
        return nullptr;
    }

    if (*reinterpret_cast<unsigned char *>(data_pointer(0xac2028)) == 0) {
        void *cached = reinterpret_cast<FindVolotileFn>(resolve_ptr_slot(0xabc698))(tex);
        if (cached) {
            *reinterpret_cast<int *>(bytes(cached) + 0x10) = 1;
            lift_string_assign(reinterpret_cast<lift_string *>(bytes(cached) + 0x30), fullpath.data(),
                               fullpath.size());
            *reinterpret_cast<int *>(bytes(cached) + kImageFormatOffset) =
                *reinterpret_cast<int *>(bytes(tex) + kImageFormatOffset);
        }
    }

    auto *node = ndk_umap::emplace_unique<std::string, void *>(table, fullpath, tex);
    node->value = tex;

    // The alpha companion is named by the requested name plus the ".9.png" suffix at 0xac2178.
    const std::string alpha_name =
        host_name + lift_string_to_std(data_pointer(0xac2178));
    if (*reinterpret_cast<int *>(bytes(img) + kImageFormatOffset) == kAlphaFormat && !alpha_name.empty() &&
        reinterpret_cast<IsFileExistFn>(vtable_slot_fn(fileUtils, kIsFileExistSlot))(fileUtils, alpha_name)) {
        alignas(8) unsigned char alpha_image[kImageSize];
        lift_fcall(kImageCtor, alpha_image);
        lift_string alpha_blob{};
        lift_string_assign(&alpha_blob, alpha_name.data(), alpha_name.size());
        lift_fcall(kImageInitWithImageFile, alpha_image, &alpha_blob);

        void *alpha_tex = ::operator new(kTextureSize, std::nothrow);
        if (alpha_tex) {
            lift_fcall(kTextureCtor, alpha_tex);
            if (reinterpret_cast<InitWithImageFn>(resolve_ptr_slot(0xaba900))(alpha_tex, alpha_image)) {
                lift_fcall(kSetAlphaTexture, tex, alpha_tex);
            }
            lift_fcall(kRefRelease, alpha_tex);
        }
        image_dtor_d2(alpha_image);
    }

    lift_fcall(kParseNinePatchImage, self, img, tex, name);
    lift_fcall(kRefRelease, img);
    return tex;
}

// TextureCache::addImage(Image*, std::string const&) (0x7892a4). Returns the cached or newly created
// Texture2D for name, autoreleased. The return value is not checked against null, matching the original.
void *texture_cache_add_image_with_image(void *self, void *img, const void *name) {
    const std::string key = lift_string_to_std(name);
    ndk_umap::Table *table = cache_table(self);

    void *tex = nullptr;
    if (auto *node = ndk_umap::find<std::string, void *>(table, key, ndk_umap::hash_of(key))) {
        tex = node->value;
    } else {
        tex = ::operator new(kTextureSize, std::nothrow);
        if (!tex) {
            return nullptr;
        }
        lift_fcall(kTextureCtor, tex);
        reinterpret_cast<InitWithImageFn>(resolve_ptr_slot(0xaba900))(tex, img);
        auto *inserted = ndk_umap::emplace_unique<std::string, void *>(table, key, tex);
        inserted->value = tex;
        cocos2d_Ref_retain(reinterpret_cast<Ref *>(tex));
        cocos2d_Ref_autorelease(reinterpret_cast<Ref *>(tex));
    }

    void *cached = reinterpret_cast<void *>(lift_fcall(kFindVolotileTexture, tex));
    cocos2d_Ref_retain(reinterpret_cast<Ref *>(img));
    *reinterpret_cast<void **>(bytes(cached) + 8) = img;
    *reinterpret_cast<int *>(bytes(cached) + 0x10) = 4;
    return tex;
}

// TextureCache::getTextureForKey(std::string const&) (0x7898f8). Looks up the key, then its resolved full path on a
// miss. Returns the cached Texture2D* or null.
void *texture_cache_get_texture_for_key(void *self, const void *key) {
    const std::string host_key = lift_string_to_std(key);
    ndk_umap::Table *table = cache_table(self);
    if (auto *node = ndk_umap::find<std::string, void *>(table, host_key, ndk_umap::hash_of(host_key))) {
        return node->value;
    }

    void *fileUtils = reinterpret_cast<void *>(lift_fcall(kFileUtilsGetInstance));
    const std::string fullpath = valkyrie_file_utils_full_path(fileUtils, host_key);
    if (auto *node = ndk_umap::find<std::string, void *>(table, fullpath, ndk_umap::hash_of(fullpath))) {
        return node->value;
    }
    return nullptr;
}

}  // namespace

static lift_fn_register lift_reg_texture_cache_add_image(0x788e9cUL,
                                                         reinterpret_cast<void *>(&texture_cache_add_image));
static lift_fn_register lift_reg_texture_cache_get_texture_for_key(
    0x7898f8UL, reinterpret_cast<void *>(&texture_cache_get_texture_for_key));
static lift_fn_register lift_reg_texture_cache_add_image_with_image(
    0x7892a4UL, reinterpret_cast<void *>(&texture_cache_add_image_with_image));
static lift_fn_register lift_reg_image_dtor_d2(0x72e7f8UL, reinterpret_cast<void *>(&image_dtor_d2));
static lift_fn_register lift_reg_image_dtor_d0(0x72e89cUL, reinterpret_cast<void *>(&image_dtor_d0));
