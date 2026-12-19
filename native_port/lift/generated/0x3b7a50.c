#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x3b7a50

void lift_c_cocos2d_GLViewImpl_create__0x3b7a50(void *param_1);
void lift_c_cocos2d_GLViewImpl_create__0x3b7a50(void *param_1)

{
  lift_icall((void *)&PTR_create_00baf5b8, param_1);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_GLViewImpl_create__0x3b7a50(0x2b7a50UL, reinterpret_cast<void *>(&lift_c_cocos2d_GLViewImpl_create__0x3b7a50));
