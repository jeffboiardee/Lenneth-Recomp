#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initialize @ 0x3b59e0

void lift_c_cocos2d_RenderState_initialize__0x3b59e0(void);
void lift_c_cocos2d_RenderState_initialize__0x3b59e0(void)

{
  lift_icall((void *)&PTR_initialize_00bae580);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_RenderState_initialize__0x3b59e0(0x2b59e0UL, reinterpret_cast<void *>(&lift_c_cocos2d_RenderState_initialize__0x3b59e0));
