#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawMessage @ 0x4b6688

/* TitleFontManager_drawMessage(float, float, float, int, unsigned char, unsigned char, int,
   unsigned char, int, unsigned char, int) */

int TitleFontManager_drawMessage(float param_1,float param_2,float param_3,int param_4,uchar param_5,uchar param_6,
              int param_7,uchar param_8,int param_9,uchar param_10,int param_11)

{
  return param_4;
}


static lift_fn_register lift_reg_TitleFontManager_drawMessage(0x3b6688UL, (void *)static_cast<int (*)(float, float, float, int, uchar, uchar, int, uchar, int, uchar, int)>(&TitleFontManager_drawMessage));
