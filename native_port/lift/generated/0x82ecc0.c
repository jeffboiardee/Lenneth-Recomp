#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" bool etc1_pkm_is_valid(void *param_1);
// detectFormat @ 0x82ecc0

/* cocos2d_Image_detectFormat(unsigned char const*, long) */

undefined4 __thiscall cocos2d_Image_detectFormat(Image *self,uchar *param_1,long param_2)

{
  int iVar1;
  size_t __n;
  undefined4 uVar2;
  
  if (param_2 < 9) {
    if (param_2 < 5) goto LAB_0082ed14;
  }
  else if (*(long *)param_1 == 0xa1a0a0d474e5089) {
    return 1;
  }
  if (*(short *)param_1 == -0x2701) {
    return 0;
  }
LAB_0082ed14:
  if (0x33 < (ulong)param_2) {
    __n = __strlen_chk(&DAT_00a43bd2,5);
    iVar1 = memcmp(param_1 + 0x2c,&DAT_00a43bd2,__n);
    if ((iVar1 == 0) || (*(int *)param_1 == 0x3525650)) {
      return 4;
    }
  }
  iVar1 = etc1_pkm_is_valid(param_1);
  if (iVar1 == 0) {
    iVar1 = strncmp((char *)param_1,"DDS",3);
    if (iVar1 == 0) {
      uVar2 = 6;
    }
    else {
      iVar1 = strncmp((char *)(param_1 + 1),"KTX",3);
      uVar2 = 7;
      if (iVar1 != 0) {
        uVar2 = 10;
      }
    }
  }
  else {
    uVar2 = 5;
  }
  return uVar2;
}


static lift_fn_register lift_reg_cocos2d_Image_detectFormat(0x72ecc0UL, (void *)static_cast<undefined4 (*)(Image *, uchar *, long)>(&cocos2d_Image_detectFormat));
