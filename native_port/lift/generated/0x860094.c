#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Color4B @ 0x860094

/* cocos2d_Color4B_Color4B() */

void __thiscall cocos2d_Color4B_Color4B(Color4B *self)

{
  *(undefined4 *)self = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_Color4B_Color4B(0x760094UL, (void *)static_cast<void (*)(Color4B *)>(&cocos2d_Color4B_Color4B));
