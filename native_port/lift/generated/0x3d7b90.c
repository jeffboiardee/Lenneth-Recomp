#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getBytes @ 0x3d7b90

void __thiscall lift_c_cocos2d_Data_getBytes__0x3d7b90(Data *self);
void __thiscall lift_c_cocos2d_Data_getBytes__0x3d7b90(Data *self)

{
  lift_icall((void *)&PTR_getBytes_00bbf658, self);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_Data_getBytes__0x3d7b90(0x2d7b90UL, reinterpret_cast<void *>(&lift_c_cocos2d_Data_getBytes__0x3d7b90));
