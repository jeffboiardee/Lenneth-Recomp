#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Size @ 0x832244

/* cocos2d_Size_Size() */

void __thiscall cocos2d_Size_Size(Size *self)

{
  *(undefined8 *)self = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_Size_Size_v(0x732244UL, (void *)static_cast<void (*)(Size *)>(&cocos2d_Size_Size));
