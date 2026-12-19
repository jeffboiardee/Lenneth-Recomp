#include <cstdint>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::GLProgram::use() (ELF 0x76b900). The generated body calls the unported GL::useProgram trap,
// so it binds the GL program id stored at +0xc through the registered cocos2d::GL::useProgram (ELF 0x78c23c).
namespace {

void gl_program_use(GLProgram *self) {
    auto program = *reinterpret_cast<std::uint32_t *>(reinterpret_cast<unsigned char *>(self) + 0xc);
    lift_fcall(0x78c23cUL, program);
}

}  // namespace

static lift_fn_register lift_reg_gl_program_use(0x76b900UL, reinterpret_cast<void *>(&gl_program_use));
