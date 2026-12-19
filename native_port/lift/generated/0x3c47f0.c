#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setBlend @ 0x3c47f0

void __thiscall lift_c_cocos2d_RenderState_StateBlock_setBlend__0x3c47f0(StateBlock *self,bool param_1);
void __thiscall lift_c_cocos2d_RenderState_StateBlock_setBlend__0x3c47f0(StateBlock *self,bool param_1)

{
  lift_icall((void *)&PTR_setBlend_00bb5c88, self,param_1);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_RenderState_StateBlock_setBlend__0x3c47f0(0x2c47f0UL, reinterpret_cast<void *>(&lift_c_cocos2d_RenderState_StateBlock_setBlend__0x3c47f0));
