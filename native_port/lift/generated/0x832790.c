#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createLookAt @ 0x832790

/* cocos2d_Mat4_createLookAt(cocos2d::Vec3 const&, cocos2d::Vec3 const&, cocos2d::Vec3 const&,
   cocos2d::Mat4*) */

void cocos2d_Mat4_createLookAt(Vec3 *param_1,Vec3 *param_2,Vec3 *param_3,Mat4 *param_4)

{
  cocos2d_Mat4_createLookAt(*(float *)param_1,*(float *)(((unsigned char *)param_1) + 4),*(float *)(((unsigned char *)param_1) + 8),*(float *)param_2,
               *(float *)(((unsigned char *)param_2) + 4),*(float *)(((unsigned char *)param_2) + 8),*(float *)param_3,
               *(float *)(((unsigned char *)param_3) + 4),*(float *)(((unsigned char *)param_3) + 8),param_4);
  return;
}


static lift_fn_register lift_reg_cocos2d_Mat4_createLookAt(0x732790UL, (void *)static_cast<void (*)(Vec3 *, Vec3 *, Vec3 *, Mat4 *)>(&cocos2d_Mat4_createLookAt));
