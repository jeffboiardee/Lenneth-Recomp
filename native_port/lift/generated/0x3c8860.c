#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// EventCustom @ 0x3c8860

void __thiscall lift_c_cocos2d_EventCustom_EventCustom__0x3c8860(EventCustom *self,void *param_1);
void __thiscall lift_c_cocos2d_EventCustom_EventCustom__0x3c8860(EventCustom *self,void *param_1)

{
  lift_icall((void *)&PTR_EventCustom_00bb7cc0, self, param_1);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_EventCustom_EventCustom__0x3c8860(0x2c8860UL, reinterpret_cast<void *>(&lift_c_cocos2d_EventCustom_EventCustom__0x3c8860));
