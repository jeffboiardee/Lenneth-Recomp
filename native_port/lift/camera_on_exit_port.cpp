#include <algorithm>
#include <cstdint>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Camera::onExit (Ghidra 0x8be1e0, vaddr 0x7be1e0). Removes the camera from its scene's
// camera vector at +0x2c0/+0x2c8, clears the camera's scene pointer, then calls Node::onExit (vaddr 0x701420).

namespace {

void camera_on_exit(void *self) {
    unsigned char *cam = static_cast<unsigned char *>(self);
    unsigned char *scene = *reinterpret_cast<unsigned char **>(cam + 0x2c0);
    if (scene != nullptr) {
        void **begin = *reinterpret_cast<void ***>(scene + 0x2c0);
        void **end = *reinterpret_cast<void ***>(scene + 0x2c8);
        void **it = std::find(begin, end, self);
        if (it != end) {
            std::memmove(it, it + 1, static_cast<std::size_t>(end - (it + 1)) * sizeof(void *));
            *reinterpret_cast<void ***>(scene + 0x2c8) = end - 1;
        }
        *reinterpret_cast<void **>(cam + 0x2c0) = nullptr;
    }
    lift_fcall(0x701420UL, self);
}

static lift_fn_register lift_reg_camera_on_exit(0x7be1e0UL, reinterpret_cast<void *>(&camera_on_exit));

}  // namespace
