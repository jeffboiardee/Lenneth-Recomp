#include <cstdint>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace {

constexpr unsigned long kCameraGetVisitingCamera = 0x7bd1c8UL;
constexpr unsigned long kCameraGetDefaultCamera = 0x7bd17cUL;
constexpr unsigned long kRendererCheckVisibility = 0x77e9e4UL;
constexpr unsigned long kNodeGetGLProgramState = 0x6ff61cUL;
constexpr unsigned long kTrianglesCommandInit = 0x78c084UL;
constexpr unsigned long kRendererAddCommand = 0x77d904UL;

// Hand port of cocos2d::Sprite::draw(Renderer*, Mat4 const&, unsigned) (vaddr 0x715ad0). When the sprite is visible,
// it refreshes the embedded TrianglesCommand at +0x340 and queues it on the renderer. Visibility is cached at +0x4b3
// and reused only when drawing under the default camera without the force flag.
void sprite_draw(void *self, void *renderer, void *mat, unsigned int flags) {
    unsigned char *sprite = static_cast<unsigned char *>(self);
    if (*reinterpret_cast<void **>(sprite + 0x330) == nullptr) {
        return;
    }

    unsigned char *visiting = reinterpret_cast<unsigned char *>(lift_fcall(kCameraGetVisitingCamera));
    unsigned char *default_camera = reinterpret_cast<unsigned char *>(lift_fcall(kCameraGetDefaultCamera));
    unsigned char visible;
    if (visiting == default_camera && !(flags & 1) && visiting[0x3f1] == 0) {
        visible = sprite[0x4b3] != 0;
    } else {
        visible = static_cast<unsigned char>(lift_fcall(kRendererCheckVisibility, renderer, mat, sprite + 0x68) & 1);
    }
    sprite[0x4b3] = visible;
    if (!visible) {
        return;
    }

    float z = *reinterpret_cast<float *>(sprite + 0x15c);
    void *texture = *reinterpret_cast<void **>(sprite + 0x330);
    void *state = reinterpret_cast<void *>(lift_fcall(kNodeGetGLProgramState, self));
    uint64_t blend = *reinterpret_cast<uint64_t *>(sprite + 0x324);
    unsigned char *cmd = sprite + 0x340;
    lift_fcall(kTrianglesCommandInit, cmd, z, texture, state, blend, sprite + 0x490, mat, flags);
    lift_fcall(kRendererAddCommand, renderer, cmd);
}

}  // namespace

static lift_fn_register lift_reg_sprite_draw(0x715ad0UL, reinterpret_cast<void *>(&sprite_draw));
