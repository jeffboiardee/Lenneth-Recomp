#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getSize @ 0x3cebe0

void __thiscall lift_c_cocos2d_Data_getSize__0x3cebe0(Data *self);
void __thiscall lift_c_cocos2d_Data_getSize__0x3cebe0(Data *self)

{
  lift_icall((void *)&PTR_getSize_00bbae80, self);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_Data_getSize__0x3cebe0(0x2cebe0UL, reinterpret_cast<void *>(&lift_c_cocos2d_Data_getSize__0x3cebe0));
