#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getCurrentPool @ 0x3ced00

void __thiscall lift_c_cocos2d_PoolManager_getCurrentPool__0x3ced00(PoolManager *self);
void __thiscall lift_c_cocos2d_PoolManager_getCurrentPool__0x3ced00(PoolManager *self)

{
  lift_icall((void *)&PTR_getCurrentPool_00bbaf10, self);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_PoolManager_getCurrentPool__0x3ced00(0x2ced00UL, reinterpret_cast<void *>(&lift_c_cocos2d_PoolManager_getCurrentPool__0x3ced00));
