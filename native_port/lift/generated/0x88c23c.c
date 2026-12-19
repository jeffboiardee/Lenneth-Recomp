#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// useProgram @ 0x88c23c

/* cocos2d_GL_useProgram(unsigned int) */

void cocos2d_GL_useProgram__0x88c23c(uint param_1)

{
  if ((*(int32_t *)&DAT_00c1bc84) == param_1) {
    return;
  }
  *(uint32_t *)&DAT_00c1bc84 = (uint32_t)(param_1);
  glUseProgram();
  return;
}


static lift_fn_register lift_reg_cocos2d_GL_useProgram(0x78c23cUL, (void *)static_cast<void (*)(uint)>(&cocos2d_GL_useProgram__0x88c23c));
