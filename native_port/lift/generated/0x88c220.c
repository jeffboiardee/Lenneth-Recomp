#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// deleteProgram @ 0x88c220

/* cocos2d_GL_deleteProgram(unsigned int) */

void cocos2d_GL_deleteProgram__0x88c220(uint param_1)

{
  if ((*(int32_t *)&DAT_00c1bc84) == param_1) {
    *(uint32_t *)&DAT_00c1bc84 = (uint32_t)(0xffffffff);
  }
  glDeleteProgram();
  return;
}


static lift_fn_register lift_reg_cocos2d_GL_deleteProgram(0x78c220UL, (void *)static_cast<void (*)(uint)>(&cocos2d_GL_deleteProgram__0x88c220));
