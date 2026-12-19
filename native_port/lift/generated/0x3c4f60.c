#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setBlendSrc @ 0x3c4f60

void __thiscall lift_c_cocos2d_RenderState_StateBlock_setBlendSrc__0x3c4f60(void);
void __thiscall lift_c_cocos2d_RenderState_StateBlock_setBlendSrc__0x3c4f60(void)

{
  lift_icall((void *)&PTR_setBlendSrc_00bb6040);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_RenderState_StateBlock_setBlendSrc__0x3c4f60(0x2c4f60UL, reinterpret_cast<void *>(&lift_c_cocos2d_RenderState_StateBlock_setBlendSrc__0x3c4f60));
