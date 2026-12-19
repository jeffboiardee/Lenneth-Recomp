#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setBlendDst @ 0x3d1ff0

void __thiscall lift_c_cocos2d_RenderState_StateBlock_setBlendDst__0x3d1ff0(void);
void __thiscall lift_c_cocos2d_RenderState_StateBlock_setBlendDst__0x3d1ff0(void)

{
  lift_icall((void *)&PTR_setBlendDst_00bbc888);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_RenderState_StateBlock_setBlendDst__0x3d1ff0(0x2d1ff0UL, reinterpret_cast<void *>(&lift_c_cocos2d_RenderState_StateBlock_setBlendDst__0x3d1ff0));
