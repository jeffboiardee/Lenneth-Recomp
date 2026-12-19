#include <cstdint>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of Camera::setScene (Ghidra 0x7be084) and Camera::onEnter (Ghidra 0x7be03c), verified
// against the disassembly of libMyGame.so. A Camera stores its scene at +0x2c0. A Scene stores its
// cameras in a std::vector at +0x2c0 (begin), +0x2c8 (end), +0x2d0 (cap) and sets a dirty flag at
// +0x2e0 when a camera is attached. The vector grows with malloc/free instead of the libc++ slow path.

namespace {

constexpr unsigned long kScene = 0x2c0;
constexpr unsigned long kCameraBegin = 0x2c0;
constexpr unsigned long kCameraEnd = 0x2c8;
constexpr unsigned long kCameraCap = 0x2d0;
constexpr unsigned long kSceneDirty = 0x2e0;
constexpr unsigned long kGetSceneSlot = 0x358;
constexpr unsigned long kNodeOnEnter = 0x7012dcUL;

unsigned char *&field_ref(unsigned char *base, unsigned long off) {
    return *reinterpret_cast<unsigned char **>(base + off);
}

void **vector_slot(unsigned char *base, unsigned long off) {
    return reinterpret_cast<void **>(base + off);
}

void vector_push_back(unsigned char *owner, unsigned long beginOff, void *value) {
    void **begin = reinterpret_cast<void **>(*vector_slot(owner, beginOff));
    void **end = reinterpret_cast<void **>(*vector_slot(owner, beginOff + 8));
    void **cap = reinterpret_cast<void **>(*vector_slot(owner, beginOff + 16));
    if (end != cap) {
        *end = value;
        *vector_slot(owner, beginOff + 8) = end + 1;
        return;
    }
    std::size_t size = static_cast<std::size_t>(end - begin);
    std::size_t newCap = size != 0 ? size * 2 : 1;
    void **grown = static_cast<void **>(std::malloc(newCap * sizeof(void *)));
    if (size != 0) {
        std::memcpy(grown, begin, size * sizeof(void *));
    }
    grown[size] = value;
    std::free(begin);
    *vector_slot(owner, beginOff) = grown;
    *vector_slot(owner, beginOff + 8) = grown + size + 1;
    *vector_slot(owner, beginOff + 16) = grown + newCap;
}

void cocos2d_Camera_setScene(unsigned char *self, unsigned char *scene) {
    unsigned char *current = field_ref(self, kScene);
    if (current == scene) {
        return;
    }
    if (current != nullptr) {
        void **begin = reinterpret_cast<void **>(*vector_slot(current, kCameraBegin));
        void **end = reinterpret_cast<void **>(*vector_slot(current, kCameraEnd));
        void **found = begin;
        while (found != end && *found != self) {
            ++found;
        }
        if (found != end) {
            std::memmove(found, found + 1, static_cast<std::size_t>(end - found - 1) * sizeof(void *));
            *vector_slot(current, kCameraEnd) = end - 1;
        }
        field_ref(self, kScene) = nullptr;
    }
    if (scene == nullptr) {
        return;
    }
    field_ref(self, kScene) = scene;
    void **begin = reinterpret_cast<void **>(*vector_slot(scene, kCameraBegin));
    void **end = reinterpret_cast<void **>(*vector_slot(scene, kCameraEnd));
    bool present = false;
    for (void **it = begin; it != end; ++it) {
        if (*it == self) {
            present = true;
            break;
        }
    }
    if (!present) {
        vector_push_back(scene, kCameraBegin, self);
    }
    scene[kSceneDirty] = 1;
}

void cocos2d_Camera_onEnter(unsigned char *self) {
    if (field_ref(self, kScene) == nullptr) {
        unsigned char *scene = reinterpret_cast<unsigned char *>(
            lift_icall(reinterpret_cast<void *>(*reinterpret_cast<std::uintptr_t *>(self) + kGetSceneSlot), self));
        if (scene != nullptr) {
            cocos2d_Camera_setScene(self, scene);
        }
    }
    reinterpret_cast<void (*)(void *)>(lift_resolve(kNodeOnEnter))(self);
}

static lift_fn_register lift_reg_camera_set_scene(0x7be084UL, reinterpret_cast<void *>(&cocos2d_Camera_setScene));
static lift_fn_register lift_reg_camera_on_enter(0x7be03cUL, reinterpret_cast<void *>(&cocos2d_Camera_onEnter));

}  // namespace
