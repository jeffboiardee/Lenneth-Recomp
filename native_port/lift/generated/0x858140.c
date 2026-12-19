#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Value @ 0x858140

/* cocos2d_Value_Value() */

void __thiscall cocos2d_Value_Value(Value *self)

{
  *(undefined4 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)self = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_Value_Value(0x758140UL, (void *)static_cast<void (*)(Value *)>(&cocos2d_Value_Value));
