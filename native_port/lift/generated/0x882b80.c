#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// convertDataToFormat @ 0x882b80

/* cocos2d_Texture2D_convertDataToFormat(unsigned char const*, long,
   cocos2d::Texture2D::PixelFormat, cocos2d::Texture2D::PixelFormat, unsigned char**, long*) */

ulong cocos2d_Texture2D_convertDataToFormat(undefined8 param_1,undefined8 param_2,uint param_3,uint param_4,undefined8 *param_5
                ,undefined8 *param_6)

{
  ulong uVar1;
  
  if ((param_4 != param_3) && (param_4 != 0)) {
    switch(param_3) {
    case 2:
      uVar1 = (decltype(uVar1))cocos2d_Texture2D_convertRGBA8888ToFormat(param_1,param_2,param_4,param_5,param_6);
      return uVar1;
    case 3:
      uVar1 = (decltype(uVar1))cocos2d_Texture2D_convertRGB888ToFormat(param_1,param_2,param_4,param_5,param_6);
      return uVar1;
    case 6:
      uVar1 = (decltype(uVar1))cocos2d_Texture2D_convertI8ToFormat(param_1,param_2,param_4,param_5,param_6);
      return uVar1;
    case 7:
      uVar1 = (decltype(uVar1))cocos2d_Texture2D_convertAI88ToFormat(param_1,param_2,param_4,param_5,param_6);
      return uVar1;
    }
  }
  *param_5 = (undefined8)(param_1);
  *param_6 = param_2;
  return (ulong)param_3;
}


static lift_fn_register lift_reg_cocos2d_Texture2D_convertDataToFormat(0x782b80UL, (void *)static_cast<ulong (*)(undefined8, undefined8, uint, uint, undefined8 *, undefined8 *)>(&cocos2d_Texture2D_convertDataToFormat));
