#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Vec3 @ 0x8361bc

/* cocos2d_Vec3_Vec3(float, float, float) */

void __thiscall cocos2d_Vec3_Vec3(Vec3 *self,float param_1,float param_2,float param_3)

{
  *(float *)self = param_1;
  *(float *)(((unsigned char *)self) + 4) = param_2;
  *(float *)(((unsigned char *)self) + 8) = param_3;
  return;
}

static lift_fn_register lift_reg_cocos2d_Vec3_Vec3_7361bc(0x7361bcUL, (void *)static_cast<void (*)(Vec3 *, float, float, float)>(&cocos2d_Vec3_Vec3));
