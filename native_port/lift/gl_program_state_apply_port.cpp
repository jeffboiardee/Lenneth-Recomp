#include <cstdint>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::GLProgramState::apply(Mat4 const&) (ELF 0x773a44). It has no registered body, and the
// generated thunk at 0x3d36d0 dispatches here through PTR_apply. The call order matches the Ghidra body.
namespace {

void gl_program_state_apply(GLProgramState *self, Mat4 *modelView) {
    auto *base = reinterpret_cast<unsigned char *>(self);
    lift_fcall(0x773bf4UL, self);

    void *program = *reinterpret_cast<void **>(base + 0xb8);
    lift_fcall(0x76b900UL, program);
    lift_fcall(0x2b5e50UL, program, modelView);

    lift_fcall(0x773adcUL, self, true);
    lift_fcall(0x773bf4UL, self);

    // Uniform list at +0x48: the first word of each node is the next pointer, and the UniformValue sits at +0x18.
    for (auto *node = *reinterpret_cast<unsigned char **>(base + 0x48); node != nullptr;
         node = *reinterpret_cast<unsigned char **>(node)) {
        lift_fcall(0x772168UL, node + 0x18);
    }
}

}  // namespace

static lift_fn_register lift_reg_gl_program_state_apply(0x773a44UL, reinterpret_cast<void *>(&gl_program_state_apply));
