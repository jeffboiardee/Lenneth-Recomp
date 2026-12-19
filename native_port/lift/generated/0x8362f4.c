#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// dot @ 0x8362f4

/* cocos2d_Vec3_dot(cocos2d::Vec3 const&, cocos2d::Vec3 const&) */

float cocos2d_Vec3_dot__0x8362f4(Vec3 *param_1,Vec3 *param_2)

{
  return *(float *)param_1 * *(float *)((unsigned char *)param_2) + lift_f32lo(*(undefined8 *)(((unsigned char *)param_1) + 4)) * lift_f32lo(*(undefined8 *)(((unsigned char *)param_2) + 4)) +
         lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)param_1) + 4))) *
         lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)param_2) + 4)));
}


static lift_fn_register lift_reg_cocos2d_Vec3_dot(0x7362f4UL, (void *)static_cast<float (*)(Vec3 *, Vec3 *)>(&cocos2d_Vec3_dot__0x8362f4));
