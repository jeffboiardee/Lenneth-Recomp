#include <cstdint>
#include <cstring>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace {

constexpr unsigned long kCameraGetVisitingCamera = 0x7bd1c8UL;
constexpr unsigned long kCameraGetDepthInView = 0x7bdf64UL;

// Hand port of cocos2d::RenderCommand::init(float, Mat4 const&, unsigned) (vaddr 0x77aefc). Stores z at +0xc,
// the 3D flag at +0x12 and depth at +0x14. Bit 3 of flags selects the 3D depth path.
// The depth path is not ported: Camera::getDepthInView (0x7bdf64) returns a float in s0, which lift_fcall
// cannot read back, so it is only safe while no 3D-flagged command reaches here.
void render_command_init(void *self, float z, const void *mat, unsigned int flags) {
    auto *cmd = static_cast<unsigned char *>(self);
    std::memcpy(cmd + 0xc, &z, sizeof(z));
    if (!(flags & 8)) {
        cmd[0x12] = 0;
        int32_t zero = 0;
        std::memcpy(cmd + 0x14, &zero, sizeof(zero));
        return;
    }
    void *camera = reinterpret_cast<void *>(lift_fcall(kCameraGetVisitingCamera));
    if (camera != nullptr) {
        lift_fcall(kCameraGetDepthInView, camera, mat);
    }
    cmd[0x12] = 1;
}

}  // namespace

static lift_fn_register lift_reg_render_command_init(0x77aefcUL, reinterpret_cast<void *>(&render_command_init));
// CustomCommand::init(float, Mat4 const&, unsigned int) at 0x76a064 is a bare tail jump to RenderCommand::init.
static lift_fn_register lift_reg_custom_command_init(0x76a064UL, reinterpret_cast<void *>(&render_command_init));
