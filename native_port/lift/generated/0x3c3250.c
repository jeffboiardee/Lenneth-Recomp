#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// restore @ 0x3c3250

void lift_c_cocos2d_RenderState_StateBlock_restore__0x3c3250(long param_1);
void lift_c_cocos2d_RenderState_StateBlock_restore__0x3c3250(long param_1)

{
  lift_icall((void *)&PTR_restore_00bb51b8, param_1);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_RenderState_StateBlock_restore__0x3c3250(0x2c3250UL, reinterpret_cast<void *>(&lift_c_cocos2d_RenderState_StateBlock_restore__0x3c3250));
