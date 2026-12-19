#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setFilter @ 0x3b9840

void __thiscall cocos2d_ZipFile_setFilter__0x3b9840(ZipFile *self,void *param_1)

{
  lift_icall((void *)&PTR_setFilter_00bb04b0, self, param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_ZipFile_setFilter__0x3b9840(0x2b9840UL, reinterpret_cast<void *>(&cocos2d_ZipFile_setFilter__0x3b9840));
