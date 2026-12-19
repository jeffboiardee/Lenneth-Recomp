#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~Vec3 @ 0x83627c

/* cocos2d_Vec3_dtor() */

void __thiscall cocos2d_Vec3_dtor(Vec3 *self)

{
  return;
}

static lift_fn_register lift_reg_cocos2d_Vec3_dtor_73627c(0x73627cUL, (void *)static_cast<void (*)(Vec3 *)>(&cocos2d_Vec3_dtor));
