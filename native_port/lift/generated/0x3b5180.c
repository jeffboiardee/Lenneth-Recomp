#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDepthWrite @ 0x3b5180

void __thiscall lift_c_cocos2d_RenderState_StateBlock_setDepthWrite__0x3b5180(StateBlock *self,bool param_1);
void __thiscall lift_c_cocos2d_RenderState_StateBlock_setDepthWrite__0x3b5180(StateBlock *self,bool param_1)

{
  lift_icall((void *)&PTR_setDepthWrite_00bae150, self,param_1);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_RenderState_StateBlock_setDepthWrite__0x3b5180(0x2b5180UL, reinterpret_cast<void *>(&lift_c_cocos2d_RenderState_StateBlock_setDepthWrite__0x3b5180));
