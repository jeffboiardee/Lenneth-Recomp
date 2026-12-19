#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setOpenGLView @ 0x3ba780

void __thiscall lift_c_cocos2d_Director_setOpenGLView__0x3ba780(Director *self,GLView *param_1);
void __thiscall lift_c_cocos2d_Director_setOpenGLView__0x3ba780(Director *self,GLView *param_1)

{
  lift_icall((void *)&PTR_setOpenGLView_00bb0c50, self, param_1);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_Director_setOpenGLView__0x3ba780(0x2ba780UL, reinterpret_cast<void *>(&lift_c_cocos2d_Director_setOpenGLView__0x3ba780));
