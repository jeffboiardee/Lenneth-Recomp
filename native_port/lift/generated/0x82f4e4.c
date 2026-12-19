#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void s3tc_decode_bridge(void *, void *, int, int, int);
#define s3tc_decode(a, b, c, d, e) s3tc_decode_bridge((void *)(a), (void *)(b), (c), (d), (e))
// initWithS3TCData @ 0x82f4e4

/* cocos2d_Image_initWithS3TCData(unsigned char const*, long) */

undefined8 __thiscall cocos2d_Image_initWithS3TCData(Image *self,uchar *param_1,long param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  void *__dest;
  Configuration *pCVar4;
  ulong uVar5;
  void *pvVar6;
  int iVar7;
  undefined4 uVar8;
  uint uVar9;
  long lVar10;
  int iVar11;
  uint uVar12;
  long lVar13;
  uint uVar14;
  Image *pIVar15;
  size_t sVar16;
  int local_64;
  
  sVar16 = param_2 - 0x80;
  __dest = malloc(sVar16);
  memcpy(__dest,param_1 + 0x80,sVar16);
  uVar12 = *(uint *)(param_1 + 0x10);
  *(uint *)(((unsigned char *)self) + 0x20) = uVar12;
  uVar14 = *(uint *)(param_1 + 0xc);
  *(uint *)(((unsigned char *)self) + 0x24) = uVar14;
  uVar9 = *(uint *)(param_1 + 0x1c);
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  if (uVar9 < 2) {
    uVar9 = 1;
  }
  *(uint *)(((unsigned char *)self) + 0x138) = uVar9;
  iVar7 = 8;
  if (*(int *)(param_1 + 0x54) != 0x31545844) {
    iVar7 = 0x10;
  }
  pCVar4 = (Configuration *)cocos2d_Configuration_getInstance();
  uVar5 = (decltype(uVar5))cocos2d_Configuration_supportsS3TC(pCVar4);
  if ((uVar5 & 1) == 0) {
    sVar16 = *(size_t *)(((unsigned char *)self) + 0x18);
    if ((0 < *(int *)(((unsigned char *)self) + 0x138)) && (uVar12 != 0 || uVar14 != 0)) {
      iVar11 = 1;
      do {
        if (uVar12 == 0) {
          uVar12 = 1;
        }
        if (uVar14 == 0) {
          uVar14 = 1;
        }
        sVar16 = sVar16 + (long)(int)(uVar14 * uVar12 * 4);
        if (*(int *)(((unsigned char *)self) + 0x138) <= iVar11) break;
        uVar9 = uVar12 | uVar14;
        iVar11 = iVar11 + 1;
        uVar12 = (int)uVar12 >> 1;
        uVar14 = (int)uVar14 >> 1;
      } while ((int)uVar9 >> 1 != 0);
      *(size_t *)(((unsigned char *)self) + 0x18) = sVar16;
    }
    pvVar6 = malloc(sVar16);
    *(void **)(((unsigned char *)self) + 0x10) = pvVar6;
  }
  else {
    *(size_t *)(((unsigned char *)self) + 0x18) = sVar16;
    pvVar6 = malloc(sVar16);
    *(void **)(((unsigned char *)self) + 0x10) = pvVar6;
    memcpy(pvVar6,__dest,sVar16);
  }
  pCVar4 = (Configuration *)cocos2d_Configuration_getInstance();
  uVar5 = (decltype(uVar5))cocos2d_Configuration_supportsS3TC(pCVar4);
  if ((uVar5 & 1) == 0) {
    uVar8 = 2;
  }
  else {
    iVar11 = *(int *)(param_1 + 0x54);
    if (iVar11 == 0x31545844) {
      uVar8 = 0xf;
    }
    else if (iVar11 == 0x35545844) {
      uVar8 = 0x11;
    }
    else {
      if (iVar11 != 0x33545844) goto LAB_0082f650;
      uVar8 = 0x10;
    }
  }
  *(undefined4 *)(((unsigned char *)self) + 0x30) = uVar8;
LAB_0082f650:
  if (0 < *(int *)(((unsigned char *)self) + 0x138)) {
    if (*(uint *)(((unsigned char *)self) + 0x20) != 0 || *(uint *)(((unsigned char *)self) + 0x24) != 0) {
      iVar11 = 0;
      pIVar15 = (Image *)(((unsigned char *)self) + 0x40);
      lVar13 = 1;
      local_64 = 0;
      uVar9 = *(uint *)(((unsigned char *)self) + 0x20);
      uVar12 = *(uint *)(((unsigned char *)self) + 0x24);
      do {
        if (uVar9 == 0) {
          uVar9 = 1;
        }
        if (uVar12 == 0) {
          uVar12 = 1;
        }
        iVar2 = uVar9 + 6;
        if (-1 < (int)(uVar9 + 3)) {
          iVar2 = uVar9 + 3;
        }
        iVar1 = uVar12 + 6;
        if (-1 < (int)(uVar12 + 3)) {
          iVar1 = uVar12 + 3;
        }
        uVar14 = (iVar1 >> 2) * iVar7 * (iVar2 >> 2);
        pCVar4 = (Configuration *)cocos2d_Configuration_getInstance();
        uVar5 = (decltype(uVar5))cocos2d_Configuration_supportsS3TC(pCVar4);
        if ((uVar5 & 1) == 0) {
          uVar3 = uVar9 * uVar12 * 4;
          if (uVar3 == 0) {
            pvVar6 = (void *)0x0;
          }
          else {
            pvVar6 = (decltype(pvVar6))lift_new((ulong)uVar3);
            memset(pvVar6,0,(ulong)uVar3);
          }
          iVar2 = *(int *)(param_1 + 0x54);
          lVar10 = (long)__dest + (long)iVar11;
          if (iVar2 == 0x35545844) {
            s3tc_decode(lVar10,pvVar6,uVar9,uVar12,5);
          }
          else if (iVar2 == 0x33545844) {
            s3tc_decode(lVar10,pvVar6,uVar9,uVar12,3);
          }
          else if (iVar2 == 0x31545844) {
                    /* try { // try from 0082f748 to 0082f78b has its CatchHandler @ 0082f82c */
            s3tc_decode(lVar10,pvVar6,uVar9,uVar12,1);
          }
          lVar10 = *(long *)(((unsigned char *)self) + 0x10);
          *(uint *)pIVar15 = uVar3;
          *(void **)(((unsigned char *)pIVar15) + -8) = (void *)(lVar10 + local_64);
          memcpy((void *)(lVar10 + local_64),pvVar6,(long)(int)uVar3);
          local_64 = uVar3 + local_64;
          if (pvVar6 != (void *)0x0) {
            lift_delete(pvVar6);
          }
        }
        else {
          lVar10 = *(long *)(((unsigned char *)self) + 0x10);
          *(uint *)pIVar15 = uVar14;
          *(long *)(((unsigned char *)pIVar15) + -8) = lVar10 + iVar11;
        }
        if (*(int *)(((unsigned char *)self) + 0x138) <= lVar13) break;
        iVar11 = uVar14 + iVar11;
        uVar14 = uVar9 | uVar12;
        pIVar15 = (Image *)(((unsigned char *)pIVar15) + 0x10);
        lVar13 = lVar13 + 1;
        uVar9 = (int)uVar9 >> 1;
        uVar12 = (int)uVar12 >> 1;
      } while ((int)uVar14 >> 1 != 0);
    }
  }
  if (__dest != (void *)0x0) {
    free(__dest);
  }
  return 1;
}


static lift_fn_register lift_reg_cocos2d_Image_initWithS3TCData(0x72f4e4UL, (void *)static_cast<undefined8 (*)(Image *, uchar *, long)>(&cocos2d_Image_initWithS3TCData));
