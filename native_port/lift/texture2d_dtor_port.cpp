// Hand ports of cocos2d::Texture2D::~Texture2D (D2, ELF 0x782230; D1 is the same address), the deleting
// destructor (D0, ELF 0x7822fc), VolatileTextureMgr::removeTexture (ELF 0x78a50c) and
// VolatileTexture::~VolatileTexture (ELF 0x78a1f0). None of them were lifted;
// the movie layer (lift/xp_movie_port.cpp) is the first code that frees a Texture2D, through Ref::release.
//
// Texture2D layout used here (3.13.1, from the disassembly): +0x18 GLuint _name, +0x30 _shaderProgram (Ref),
// +0x40 _ninePatchInfo (heap object: forward node list at +0x20, bucket array at +0x10), +0x50 std::string
// (libc++ NDK: bit 0 of the first byte = long mode, heap pointer at +0x60), +0x68 _alphaTexture (Ref).
#include <cstdint>
#include <cstdio>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"

extern "C" void lift_delete(void *);

namespace {

constexpr unsigned long kTexture2DVtable = 0xa9b7d0;       // _ZTVN7cocos2d9Texture2DE
constexpr unsigned long kVolatileTextures = 0xc8a168;      // VolatileTextureMgr::_textures (std::list<VolatileTexture*>)
constexpr unsigned long kRefRelease = 0x74f474;
constexpr unsigned long kRefDtor = 0x74f45c;
constexpr unsigned long kGlDeleteTexture = 0x78c568;

template <class T>
T &at(void *p, std::size_t off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(p) + off);
}

void call1(unsigned long vaddr, void *arg) {
    reinterpret_cast<void (*)(void *)>(lift_resolve(vaddr))(arg);
}

// VolatileTexture: +0x08 _uiImage (Ref), three libc++ strings at +0x30 (heap +0x40), +0x60 (heap +0x70) and the
// FontDefinition's font name at +0x78 (heap +0x88).
void volatile_texture_dtor(void *self) {
    if (void *image = at<void *>(self, 0x8); image != nullptr) call1(kRefRelease, image);
    if (at<std::uint8_t>(self, 0x78) & 1) lift_delete(at<void *>(self, 0x88));
    if (at<std::uint8_t>(self, 0x60) & 1) lift_delete(at<void *>(self, 0x70));
    if (at<std::uint8_t>(self, 0x30) & 1) lift_delete(at<void *>(self, 0x40));
}

// std::list node: prev +0, next +8, value +0x10. VolatileTexture::_texture is at +0.
void volatile_texture_mgr_remove_texture(void *texture) {
    auto *head = reinterpret_cast<unsigned char *>(&LIFT_DATA_AT(kVolatileTextures));
    for (unsigned char *node = at<unsigned char *>(head, 8); node != head; node = at<unsigned char *>(node, 8)) {
        void *vt = at<void *>(node, 0x10);
        if (vt == nullptr || at<void *>(vt, 0) != texture) {
            continue;
        }
        // list::remove(vt): unlink every node holding vt.
        for (unsigned char *n = at<unsigned char *>(head, 8); n != head;) {
            unsigned char *next = at<unsigned char *>(n, 8);
            if (at<void *>(n, 0x10) == vt) {
                unsigned char *prev = at<unsigned char *>(n, 0);
                at<unsigned char *>(prev, 8) = next;
                at<unsigned char *>(next, 0) = prev;
                at<std::size_t>(head, 0x10) -= 1;  // list size
                lift_delete(n);
            }
            n = next;
        }
        volatile_texture_dtor(vt);
        lift_delete(vt);
        return;
    }
}

void texture2d_dtor(void *self) {
    at<void *>(self, 0) = &LIFT_DATA_AT(kTexture2DVtable + 0x10);
    volatile_texture_mgr_remove_texture(self);
    if (void *&alpha = at<void *>(self, 0x68); alpha != nullptr) {
        call1(kRefRelease, alpha);
        alpha = nullptr;
    }
    if (void *program = at<void *>(self, 0x30); program != nullptr) {
        call1(kRefRelease, program);
    }
    if (void *info = at<void *>(self, 0x40); info != nullptr) {
        for (void *node = at<void *>(info, 0x20); node != nullptr;) {
            void *next = at<void *>(node, 0);
            lift_delete(node);
            node = next;
        }
        void *buckets = at<void *>(info, 0x10);
        at<void *>(info, 0x10) = nullptr;
        if (buckets != nullptr) lift_delete(buckets);
        lift_delete(info);
    }
    const unsigned int name = at<unsigned int>(self, 0x18);
    at<void *>(self, 0x40) = nullptr;
    if (name != 0) {
        reinterpret_cast<void (*)(unsigned int)>(lift_resolve(kGlDeleteTexture))(name);
    }
    if (at<std::uint8_t>(self, 0x50) & 1) {
        lift_delete(at<void *>(self, 0x60));
    }
    call1(kRefDtor, self);
}

void texture2d_deleting_dtor(void *self) {
    texture2d_dtor(self);
    lift_delete(self);
}

lift_fn_register reg_dtor(0x782230UL, reinterpret_cast<void *>(&texture2d_dtor));
lift_fn_register reg_d0(0x7822fcUL, reinterpret_cast<void *>(&texture2d_deleting_dtor));
lift_fn_register reg_volatile_dtor(0x78a1f0UL, reinterpret_cast<void *>(&volatile_texture_dtor));
lift_fn_register reg_remove(0x78a50cUL, reinterpret_cast<void *>(&volatile_texture_mgr_remove_texture));

}  // namespace
