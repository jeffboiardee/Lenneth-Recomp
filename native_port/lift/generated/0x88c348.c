#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bindTexture2D @ 0x88c348

/* cocos2d_GL_bindTexture2D(unsigned int) */

void cocos2d_GL_bindTexture2D__0x88c348(uint param_1)

{
  if ((*(int32_t *)&DAT_00c1bc88) == param_1) {
    return;
  }
  *(uint32_t *)&DAT_00c1bc88 = (uint32_t)(param_1);
  if ((*(int32_t *)&DAT_00c1bcd0) != 0x84c0) {
    *(uint32_t *)&DAT_00c1bcd0 = (uint32_t)(0x84c0);
    glActiveTexture(0x84c0);
  }
  glBindTexture(0xde1,param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_GL_bindTexture2D(0x78c348UL, (void *)static_cast<void (*)(uint)>(&cocos2d_GL_bindTexture2D__0x88c348));
