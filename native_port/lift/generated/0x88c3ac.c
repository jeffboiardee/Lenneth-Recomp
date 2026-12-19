#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bindTexture2DN @ 0x88c3ac

/* cocos2d_GL_bindTexture2DN(unsigned int, unsigned int) */

void cocos2d_GL_bindTexture2DN__0x88c3ac(uint param_1,uint param_2)

{
  bool bVar1;
  
  if ((&DAT_00c1bc88)[param_1] == param_2) {
    return;
  }
  bVar1 = (*(int32_t *)&DAT_00c1bcd0) != param_1 + 0x84c0;
  (&DAT_00c1bc88)[param_1] = param_2;
  if (bVar1) {
    *(uint32_t *)&DAT_00c1bcd0 = (uint32_t)(param_1 + 0x84c0);
    glActiveTexture();
  }
  glBindTexture(0xde1,param_2);
  return;
}


static lift_fn_register lift_reg_cocos2d_GL_bindTexture2DN(0x78c3acUL, (void *)static_cast<void (*)(uint, uint)>(&cocos2d_GL_bindTexture2DN__0x88c3ac));
