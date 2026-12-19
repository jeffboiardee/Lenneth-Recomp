#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithImageData @ 0x82e9e0

/* cocos2d_Image_initWithImageData(unsigned char const*, long) */

uint __thiscall cocos2d_Image_initWithImageData(Image *self,uchar *param_1,long param_2)

{
  long lVar1;
  uchar *puVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  ulong uVar6;
  sImageTGA *__ptr;
  long extraout_x1;
  uchar *local_50;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  uVar5 = 0;
  if ((param_1 != (uchar *)0x0) && (0 < param_2)) {
    local_50 = (uchar *)0x0;
    uVar6 = (decltype(uVar6))cocos2d_ZipUtils_isCCZBuffer(param_1,param_2);
    if ((uVar6 & 1) == 0) {
      uVar6 = (decltype(uVar6))cocos2d_ZipUtils_isGZipBuffer(param_1,param_2);
      if ((uVar6 & 1) == 0) {
        local_50 = (uchar *)(param_1);
      }
      else {
        param_2 = cocos2d_ZipUtils_inflateMemory(param_1,param_2,&local_50);
      }
    }
    else {
      iVar3 = cocos2d_ZipUtils_inflateCCZBuffer(param_1,param_2,&local_50);
      param_2 = (long)iVar3;
    }
    uVar4 = (decltype(uVar4))cocos2d_Image_detectFormat(self,local_50,param_2);
    puVar2 = (uchar *)(local_50);
    *(undefined4 *)(((unsigned char *)self) + 0x2c) = uVar4;
    switch(uVar4) {
    case 0:
      uVar5 = (decltype(uVar5))cocos2d_Image_initWithJpgData((uchar *)self,extraout_x1);
      break;
    case 1:
      uVar5 = (decltype(uVar5))cocos2d_Image_initWithPngData(self,local_50,param_2);
      break;
    default:
      __ptr = (sImageTGA *)cocos2d_tgaLoadBuffer(local_50,param_2);
      if ((__ptr == (sImageTGA *)0x0) || (*(int *)__ptr != 0)) {
        uVar5 = 0;
      }
      else {
        uVar5 = (decltype(uVar5))cocos2d_Image_initWithTGAData(self,__ptr);
      }
      free(__ptr);
      break;
    case 4:
      uVar6 = (decltype(uVar6))cocos2d_Image_initWithPVRv2Data(self,local_50,param_2);
      if ((uVar6 & 1) == 0) {
        uVar5 = (decltype(uVar5))cocos2d_Image_initWithPVRv3Data(self,puVar2,param_2);
      }
      else {
        uVar5 = 1;
      }
      break;
    case 5:
      uVar5 = (decltype(uVar5))cocos2d_Image_initWithETCData(self,local_50,param_2);
      break;
    case 6:
      cocos2d_Image_initWithS3TCData(self,local_50,param_2);
      uVar5 = 1;
      break;
    case 7:
      cocos2d_Image_initWithATITCData(self,local_50,param_2);
      uVar5 = 1;
    }
    if (local_50 != param_1) {
      free(local_50);
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar5 & 1;
}


static lift_fn_register lift_reg_cocos2d_Image_initWithImageData(0x72e9e0UL, (void *)static_cast<uint (*)(Image *, uchar *, long)>(&cocos2d_Image_initWithImageData));
