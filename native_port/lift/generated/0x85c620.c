#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// inflateMemory @ 0x85c620

/* cocos2d_ZipUtils_inflateMemory(unsigned char*, long, unsigned char**) */

undefined8 cocos2d_ZipUtils_inflateMemory(uchar *param_1,long param_2,uchar **param_3)

{
  int iVar1;
  uchar *__ptr;
  long local_18;
  
  local_18 = 0;
  iVar1 = cocos2d_ZipUtils_inflateMemoryWithHint(param_1,param_2,param_3,&local_18,0x40000);
  __ptr = (uchar *)(*param_3);
  if (iVar1 == 0) {
    if (__ptr != (uchar *)0x0) {
      return local_18;
    }
  }
  else if (__ptr != (uchar *)0x0) {
    free(__ptr);
    *param_3 = (uchar *)0x0;
  }
  return 0;
}


static lift_fn_register lift_reg_cocos2d_ZipUtils_inflateMemory(0x75c620UL, (void *)static_cast<undefined8 (*)(uchar *, long, uchar **)>(&cocos2d_ZipUtils_inflateMemory));
