#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// create @ 0x3bbd90

void lift_c_cocos2d_EventListenerCustom_create__0x3bbd90(void *param_1,function *param_2);
void lift_c_cocos2d_EventListenerCustom_create__0x3bbd90(void *param_1,function *param_2)

{
  lift_icall((void *)&PTR_create_00bb1758, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_EventListenerCustom_create__0x3bbd90(0x2bbd90UL, reinterpret_cast<void *>(&lift_c_cocos2d_EventListenerCustom_create__0x3bbd90));
