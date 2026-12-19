#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// transpose @ 0x834764

/* cocos2d_Mat4_transpose() */

void __thiscall cocos2d_Mat4_transpose__0x834764(Mat4 *self)

{
  cocos2d_MathUtil_transposeMatrix((float *)self,(float *)self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Mat4_transpose(0x734764UL, (void *)static_cast<void (*)(Mat4 *)>(&cocos2d_Mat4_transpose__0x834764));
