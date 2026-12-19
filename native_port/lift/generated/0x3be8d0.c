#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// AutoreleasePool @ 0x3be8d0

void __thiscall
lift_c_cocos2d_AutoreleasePool_AutoreleasePool__0x3be8d0(AutoreleasePool *self,void *param_1);
void __thiscall
lift_c_cocos2d_AutoreleasePool_AutoreleasePool__0x3be8d0(AutoreleasePool *self,void *param_1)

{
  lift_icall((void *)&PTR_AutoreleasePool_00bb2cf8, self, param_1);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_AutoreleasePool_AutoreleasePool__0x3be8d0(0x2be8d0UL, reinterpret_cast<void *>(&lift_c_cocos2d_AutoreleasePool_AutoreleasePool__0x3be8d0));
