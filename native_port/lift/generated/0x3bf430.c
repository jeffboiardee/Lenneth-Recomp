#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDepthFunction @ 0x3bf430

void __thiscall lift_c_cocos2d_RenderState_StateBlock_setDepthFunction__0x3bf430(void);
void __thiscall lift_c_cocos2d_RenderState_StateBlock_setDepthFunction__0x3bf430(void)

{
  lift_icall((void *)&PTR_setDepthFunction_00bb32a8);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_RenderState_StateBlock_setDepthFunction__0x3bf430(0x2bf430UL, reinterpret_cast<void *>(&lift_c_cocos2d_RenderState_StateBlock_setDepthFunction__0x3bf430));
