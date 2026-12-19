#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Vec3 @ 0x8361b0

/* cocos2d_Vec3_Vec3() */

void __thiscall cocos2d_Vec3_Vec3(Vec3 *self)

{
  *(undefined8 *)self = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_Vec3_Vec3(0x7361b0UL, (void *)static_cast<void (*)(Vec3 *)>(&cocos2d_Vec3_Vec3));
