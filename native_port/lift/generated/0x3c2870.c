#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// gatherGPUInfo @ 0x3c2870

void __thiscall cocos2d_Configuration_gatherGPUInfo__0x3c2870(Configuration *self)

{
  lift_icall((void *)&PTR_gatherGPUInfo_00bb4cc8, self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Configuration_gatherGPUInfo(0x2c2870UL, (void *)static_cast<void (*)(Configuration *)>(&cocos2d_Configuration_gatherGPUInfo__0x3c2870));
