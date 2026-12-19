#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// run @ 0x3c1c00

void __thiscall lift_c_cocos2d_Application_run__0x3c1c00(Application *self);
void __thiscall lift_c_cocos2d_Application_run__0x3c1c00(Application *self)

{
  lift_icall((void *)&PTR_run_00bb4690, self);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_Application_run__0x3c1c00(0x2c1c00UL, reinterpret_cast<void *>(&lift_c_cocos2d_Application_run__0x3c1c00));
