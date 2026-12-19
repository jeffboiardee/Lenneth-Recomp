#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isGZipBuffer @ 0x85cacc

/* cocos2d_ZipUtils_isGZipBuffer(unsigned char const*, long) */

bool cocos2d_ZipUtils_isGZipBuffer(uchar *param_1,long param_2)

{
  if ((param_2 < 2) || (*param_1 != '\x1f')) {
    return false;
  }
  return param_1[1] == 0x8b;
}


static lift_fn_register lift_reg_cocos2d_ZipUtils_isGZipBuffer(0x75caccUL, (void *)static_cast<bool (*)(uchar *, long)>(&cocos2d_ZipUtils_isGZipBuffer));
