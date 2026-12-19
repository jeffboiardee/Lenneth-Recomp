#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDefaultValues @ 0x3cb2c0

void __thiscall cocos2d_Director_setDefaultValues(Director *self)

{
  lift_icall((void *)&PTR_setDefaultValues_00bb91f0, self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Director_setDefaultValues(0x2cb2c0UL, (void *)static_cast<void (*)(Director *)>(&cocos2d_Director_setDefaultValues));
