#include <new>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

extern "C" void glGetIntegerv(unsigned int pname, int *params);

// Hand port of cocos2d::experimental::FrameBuffer::getOrCreateDefaultFBO(GLView*) (Ghidra 0x88d330, vaddr 0x78d330).
// The generator skipped the body because its header comment contains "cocos2d::". The constructor (0x78d838) and
// Ref::autorelease (0x74f498) are reached through their vaddrs. Byte offsets +0xc and +0x48 are the fields the body writes.
namespace {

constexpr unsigned int kGlFramebufferBinding = 0x8ca6;

template <typename T>
void store_at(unsigned char *base, unsigned long offset, T value) {
    *reinterpret_cast<T *>(base + offset) = value;
}

// FrameBuffer::FrameBuffer (Ghidra 0x88d838, vaddr 0x78d838). The generated body is excluded because it calls libc++
// tree internals. Divergence: it does not insert `this` into the global `_frameBuffers` tree, so context-loss
// restoration will not see these objects.
void frame_buffer_ctor(unsigned char *self) {
    lift_fcall(0x74f440UL, self);
    unsigned char *vtable = reinterpret_cast<unsigned char *>(lift_load(&PTR_vtable_00bc3bd8, 0, 8));
    store_at<int>(self, 0xc, 0);
    store_at<int>(self, 0x10, 0);
    store_at<unsigned long long>(self, 0x14, 1ULL);
    *reinterpret_cast<unsigned char **>(self) = vtable + 0x10;
    store_at<float>(self, 0x18, 0.0f);
    store_at<float>(self, 0x1c, 0.0f);
    store_at<float>(self, 0x20, 0.0f);
    store_at<float>(self, 0x24, 1.0f);
    store_at<float>(self, 0x28, 1.0f);
    store_at<unsigned long long>(self, 0x2c, 0ULL);
    store_at<unsigned long long>(self, 0x38, 0ULL);
    store_at<unsigned long long>(self, 0x40, 0ULL);
    store_at<unsigned long long>(self, 0x48, 0ULL);
    store_at<unsigned long long>(self, 0x50, 0ULL);
}

void *get_or_create_default_fbo(void *view) {
    unsigned char **slot = reinterpret_cast<unsigned char **>(lift_load(&PTR__defaultFBO_00bc3f20, 0, 8));
    if (*slot != nullptr) {
        return *slot;
    }

    unsigned char *fbo = static_cast<unsigned char *>(::operator new(0x58, std::nothrow));
    if (fbo != nullptr) {
        frame_buffer_ctor(fbo);
        if (view == nullptr) {
            lift_icall(reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(fbo) + 8), fbo);
            fbo = nullptr;
        } else {
            int binding = 0;
            glGetIntegerv(kGlFramebufferBinding, &binding);
            *reinterpret_cast<int *>(fbo + 0xc) = binding;
            lift_fcall(0x74f498UL, fbo);
            fbo[0x48] = 1;
        }
    }
    *slot = fbo;
    return fbo;
}

}  // namespace

static lift_fn_register lift_reg_get_or_create_default_fbo(
    0x78d330UL, reinterpret_cast<void *>(&get_or_create_default_fbo));
