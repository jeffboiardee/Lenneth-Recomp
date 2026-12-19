#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x3d2e40

void __thiscall lift_c_cocos2d_FileUtilsAndroid_init(FileUtilsAndroid *self) LIFT_C_LABEL("cocos2d_FileUtilsAndroid_init");
void __thiscall lift_c_cocos2d_FileUtilsAndroid_init(FileUtilsAndroid *self)

{
  lift_icall((void *)&PTR_init_00bbcfb0, self);
  return;
}


