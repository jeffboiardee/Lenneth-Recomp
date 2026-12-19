#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// multiply @ 0x833b7c

/* cocos2d_Mat4_multiply(cocos2d::Mat4 const&) */

void cocos2d_MathUtil_multiplyMatrix__0x8d4820(float *param_1,float *param_2,float *param_3);
void __thiscall cocos2d_Mat4_multiply__0x833b7c(Mat4 *self,Mat4 *param_1)

{
  cocos2d_MathUtil_multiplyMatrix__0x8d4820((float *)self,(float *)param_1,(float *)self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Mat4_multiply(0x733b7cUL, (void *)static_cast<void (*)(Mat4 *, Mat4 *)>(&cocos2d_Mat4_multiply__0x833b7c));
