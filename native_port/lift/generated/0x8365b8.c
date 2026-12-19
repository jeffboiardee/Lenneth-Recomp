#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// subtract @ 0x8365b8

/* cocos2d_Vec3_subtract(cocos2d::Vec3 const&, cocos2d::Vec3 const&, cocos2d::Vec3*) */

void cocos2d_Vec3_subtract__0x8365b8(Vec3 *param_1,Vec3 *param_2,Vec3 *param_3)

{
  *(float *)param_3 = *(float *)param_1 - *(float *)param_2;
  *(float *)(((unsigned char *)param_3) + 4) = *(float *)(((unsigned char *)param_1) + 4) - *(float *)(((unsigned char *)param_2) + 4);
  *(float *)(((unsigned char *)param_3) + 8) = *(float *)(((unsigned char *)param_1) + 8) - *(float *)(((unsigned char *)param_2) + 8);
  return;
}


static lift_fn_register lift_reg_cocos2d_Vec3_subtract(0x7365b8UL, (void *)static_cast<void (*)(Vec3 *, Vec3 *, Vec3 *)>(&cocos2d_Vec3_subtract__0x8365b8));
