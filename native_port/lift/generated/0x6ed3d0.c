#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getResourcePath @ 0x6ed3d0

/* cricocos2d_getResourcePath(lift_string) */

void __thiscall cricocos2d_getResourcePath(undefined8 *param_1,cricocos2d *self)

{
  undefined8 uVar1;
  undefined8 uVar2;
  
  uVar2 = *(undefined8 *)(self + 8);
  uVar1 = *(undefined8 *)self;
  param_1[2] = (undefined8)(*(undefined8 *)(self + 0x10));
  param_1[1] = (undefined8)(uVar2);
  *param_1 = (undefined8)(uVar1);
  *(undefined8 *)(self + 8) = 0;
  *(undefined8 *)(self + 0x10) = 0;
  *(undefined8 *)self = 0;
  return;
}


static lift_fn_register lift_reg_cricocos2d_getResourcePath(0x5ed3d0UL, (void *)static_cast<void (*)(undefined8 *, cricocos2d *)>(&cricocos2d_getResourcePath));
