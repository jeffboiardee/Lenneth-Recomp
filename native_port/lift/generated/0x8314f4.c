#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setPVRImagesHavePremultipliedAlpha @ 0x8314f4

/* cocos2d_Image_setPVRImagesHavePremultipliedAlpha(bool) */

void cocos2d_Image_setPVRImagesHavePremultipliedAlpha(bool param_1)

{
  DAT_00d874d0 = param_1;
  return;
}


static lift_fn_register lift_reg_cocos2d_Image_setPVRImagesHavePremultipliedAlpha(0x7314f4UL, (void *)static_cast<void (*)(bool)>(&cocos2d_Image_setPVRImagesHavePremultipliedAlpha));
