#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isCCZBuffer @ 0x85c970

/* cocos2d_ZipUtils_isCCZBuffer(unsigned char const*, long) */

bool cocos2d_ZipUtils_isCCZBuffer(uchar *param_1,long param_2)

{
  if (((((ulong)param_2 < 0x10) || (*param_1 != 'C')) || (param_1[1] != 'C')) || (param_1[2] != 'Z')
     ) {
    return false;
  }
  return param_1[3] == '!' || param_1[3] == 'p';
}


static lift_fn_register lift_reg_cocos2d_ZipUtils_isCCZBuffer(0x75c970UL, (void *)static_cast<bool (*)(uchar *, long)>(&cocos2d_ZipUtils_isCCZBuffer));
