#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getPixelFormatInfoMap @ 0x885584

/* cocos2d_Texture2D_getPixelFormatInfoMap() */

undefined * cocos2d_Texture2D_getPixelFormatInfoMap(void)

{
  return (undefined *)&PTR__pixelFormatInfoTables_00bc1dc8;
}


static lift_fn_register lift_reg_cocos2d_Texture2D_getPixelFormatInfoMap(0x785584UL, (void *)static_cast<undefined * (*)()>(&cocos2d_Texture2D_getPixelFormatInfoMap));
