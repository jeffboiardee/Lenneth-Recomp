#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0088c288(int param_1,int param_2) LIFT_C_LABEL("FUN_0088c288");
// blendFunc @ 0x88c258

/* cocos2d_GL_blendFunc(unsigned int, unsigned int) */

void cocos2d_GL_blendFunc__0x88c258(uint param_1,uint param_2)

{
  if (((*(int32_t *)&DAT_00c1bcc8) == param_1) && ((*(int32_t *)&DAT_00c1bccc) == param_2)) {
    return;
  }
  *(uint32_t *)&DAT_00c1bcc8 = (uint32_t)(param_1);
  *(uint32_t *)&DAT_00c1bccc = (uint32_t)(param_2);
  FUN_0088c288();
  return;
}


static lift_fn_register lift_reg_cocos2d_GL_blendFunc(0x78c258UL, (void *)static_cast<void (*)(uint, uint)>(&cocos2d_GL_blendFunc__0x88c258));
