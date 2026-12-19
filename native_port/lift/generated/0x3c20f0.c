#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// retain @ 0x3c20f0

void __thiscall lift_c_cocos2d_Ref_retain__0x3c20f0(Ref *self);
void __thiscall lift_c_cocos2d_Ref_retain__0x3c20f0(Ref *self)

{
  lift_icall((void *)&PTR_retain_00bb4908, self);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_Ref_retain__0x3c20f0(0x2c20f0UL, reinterpret_cast<void *>(&lift_c_cocos2d_Ref_retain__0x3c20f0));
