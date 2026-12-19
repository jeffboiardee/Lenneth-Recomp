#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDepthTest @ 0x3b73b0

void __thiscall lift_c_cocos2d_RenderState_StateBlock_setDepthTest__0x3b73b0(StateBlock *self,bool param_1);
void __thiscall lift_c_cocos2d_RenderState_StateBlock_setDepthTest__0x3b73b0(StateBlock *self,bool param_1)

{
  lift_icall((void *)&PTR_setDepthTest_00baf268, self,param_1);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_RenderState_StateBlock_setDepthTest__0x3b73b0(0x2b73b0UL, reinterpret_cast<void *>(&lift_c_cocos2d_RenderState_StateBlock_setDepthTest__0x3b73b0));
