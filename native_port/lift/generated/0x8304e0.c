#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
extern "C" int PVRTDecompressPVRTC(void *param_1,int param_2,int param_3,void *param_4,bool param_5);
long etc1_decode_image(...);
// initWithPVRv3Data @ 0x8304e0

/* cocos2d_Image_initWithPVRv3Data(unsigned char const*, long) */

undefined8 __thiscall cocos2d_Image_initWithPVRv3Data(Image *self,uchar *param_1,long param_2)

{
  int iVar1;
  alignas(8) unsigned char IVar2[0x158];
  int iVar3;
  Configuration *pCVar4;
  ulong uVar5;
  long lVar6;
  void *pvVar7;
  int iVar8;
  int iVar9;
  undefined8 *puVar10;
  long lVar11;
  undefined8 *puVar12;
  long lVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  size_t __size;
  ulong uVar17;
  int iVar18;
  Image *pIVar19;
  
  if ((ulong)param_2 < 0x34) {
    return 0;
  }
  if (*(int *)param_1 != 0x3525650) {
    return 0;
  }
  uVar17 = *(ulong *)(param_1 + 8);
  if ((long)uVar17 < 0x80000006c) {
    if (uVar17 < 0xc) {
      if ((1L << (uVar17 & 0x3f) & 0x4fU) != 0) goto LAB_00830690;
      if ((1L << (uVar17 & 0x3f) & 0xa80U) != 0) {
        pCVar4 = (Configuration *)cocos2d_Configuration_getInstance();
        uVar5 = (decltype(uVar5))cocos2d_Configuration_supportsS3TC(pCVar4);
        goto joined_r0x00830678;
      }
    }
    if (uVar17 != 0x800000061) {
      return 0;
    }
  }
  else if ((long)uVar17 < 0x105050561626772) {
    if ((long)uVar17 < 0x5060500626772) {
      if ((uVar17 != 0x80000006c) && (uVar17 != 0x8080000616c)) {
        return 0;
      }
    }
    else if ((uVar17 != 0x5060500626772) && (uVar17 != 0x8080800626772)) {
      return 0;
    }
  }
  else if ((long)uVar17 < 0x808080861626772) {
    if ((uVar17 != 0x105050561626772) && (uVar17 != 0x404040461626772)) {
      return 0;
    }
  }
  else if (uVar17 != 0x808080861626772) {
    if (uVar17 != 0x808080861726762) {
      return 0;
    }
    pCVar4 = (Configuration *)cocos2d_Configuration_getInstance();
    uVar5 = (decltype(uVar5))cocos2d_Configuration_supportsBGRA8888(pCVar4);
joined_r0x00830678:
    if ((uVar5 & 1) == 0) {
      return 0;
    }
  }
LAB_00830690:
  if ((undefined8 *)lift_load(&DAT_00d874c0, 0, 8) == (undefined8 *)0x0) {
    return 0;
  }
  puVar12 = (undefined8 *)(&DAT_00d874c0);
  puVar10 = (decltype(puVar10))lift_load(&DAT_00d874c0, 0, 8);
  do {
    if ((ulong)puVar10[4] >= uVar17) {
      puVar12 = (undefined8 *)(puVar10);
    }
    puVar10 = (undefined8 *)puVar10[(ulong)puVar10[4] < uVar17];
  } while (puVar10 != (undefined8 *)0x0);
  if ((undefined8 **)puVar12 == (undefined8 **)&DAT_00d874c0) {
    return 0;
  }
  if (uVar17 < (ulong)puVar12[4]) {
    return 0;
  }
  lVar6 = (decltype(lVar6))cocos2d_Texture2D_getPixelFormatInfoMap();
  puVar12 = (decltype(puVar12))lift_load(&DAT_00d874c0, 0, 8);
  if ((undefined8 *)lift_load(&DAT_00d874c0, 0, 8) != (undefined8 *)0x0) {
    do {
      while ((ulong)puVar12[4] <= uVar17) {
        if (uVar17 <= (ulong)puVar12[4]) goto LAB_00830710;
        puVar12 = (undefined8 *)puVar12[1];
        if (puVar12 == (undefined8 *)0x0) goto LAB_00830ab4;
      }
      puVar12 = (undefined8 *)*puVar12;
    } while (puVar12 != (undefined8 *)0x0);
LAB_00830ab4:
                    /* WARNING: Subroutine does not return */
    FUN_003ea158("map::at:  key not found");
  }
LAB_00830710:
  if (puVar12 == (undefined8 *)0x0) goto LAB_00830ab4;
  iVar8 = *(int *)(puVar12 + 5);
  if (iVar8 - 10U < 4) {
    pCVar4 = (Configuration *)cocos2d_Configuration_getInstance();
    uVar5 = (decltype(uVar5))cocos2d_Configuration_supportsPVRTC(pCVar4);
    if ((uVar5 & 1) == 0) {
      iVar8 = 2;
    }
LAB_00830738:
    lVar11 = *(long *)(lVar6 + 8);
  }
  else {
    if (iVar8 != 0xe) goto LAB_00830738;
    pCVar4 = (Configuration *)cocos2d_Configuration_getInstance();
    uVar5 = (decltype(uVar5))cocos2d_Configuration_supportsETC(pCVar4);
    iVar8 = 0xe;
    if ((uVar5 & 1) == 0) {
      iVar8 = 3;
    }
    lVar11 = *(long *)(lVar6 + 8);
  }
  if (lVar11 != 0) {
    lVar13 = lVar6 + 8;
    do {
      if (iVar8 <= *(int *)(lVar11 + 0x1c)) {
        lVar13 = lVar11;
      }
      lVar11 = *(long *)(lVar11 + (ulong)(*(int *)(lVar11 + 0x1c) < iVar8) * 8);
    } while (lVar11 != 0);
    if ((lVar13 != lVar6 + 8) && (*(int *)(lVar13 + 0x1c) <= iVar8)) goto LAB_008307a0;
  }
  lVar13 = lVar6 + 8;
LAB_008307a0:
  lVar6 = (decltype(lVar6))cocos2d_Texture2D_getPixelFormatInfoMap();
  if (lVar13 == lVar6 + 8) {
    return 0;
  }
  *(undefined4 *)(((unsigned char *)self) + 0x30) = *(undefined4 *)(lVar13 + 0x1c);
  iVar8 = *(int *)(lVar13 + 0x2c);
  if ((param_1[4] >> 1 & 1) != 0) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0x13c) = 0x1;
  }
  iVar14 = *(int *)(param_1 + 0x18);
  iVar15 = *(int *)(param_1 + 0x1c);
  *(int *)(((unsigned char *)self) + 0x20) = iVar15;
  *(int *)(((unsigned char *)self) + 0x24) = iVar14;
  __size = (param_2 - (ulong)*(uint *)(param_1 + 0x30)) - 0x34;
  *(size_t *)(((unsigned char *)self) + 0x18) = __size;
  pvVar7 = malloc(__size);
  *(void **)(((unsigned char *)self) + 0x10) = pvVar7;
  memcpy(pvVar7,param_1 + (ulong)*(uint *)(param_1 + 0x30) + 0x34,__size);
  iVar18 = *(int *)(param_1 + 0x2c);
  *(int *)(((unsigned char *)self) + 0x138) = iVar18;
  if (iVar18 < 1) {
    lift_store(&IVar2, (uint64_t)((*(uint64_t *)(((unsigned char *)self) + 0x28))));
  }
  else {
    lVar6 = 0;
    iVar18 = 0;
    pIVar19 = (Image *)(((unsigned char *)self) + 0x40);
    do {
      if ((long)uVar17 < 6) {
        if (1 < uVar17) {
          if (uVar17 - 2 < 2) {
            pCVar4 = (Configuration *)cocos2d_Configuration_getInstance();
            uVar5 = (decltype(uVar5))cocos2d_Configuration_supportsPVRTC(pCVar4);
            if ((uVar5 & 1) == 0) {
              iVar8 = iVar14 * iVar15 * 4;
              *(unsigned char *)((char *)((unsigned char *)self) + 0x28) = 0x1;
              *(int *)pIVar19 = iVar8;
              if (iVar14 * iVar15 < 0) {
                iVar8 = -1;
              }
              pvVar7 = operator_new__((long)iVar8,(nothrow_t *)PTR_nothrow_00bc58f0);
              *(void **)(((unsigned char *)pIVar19) + -8) = pvVar7;
              PVRTDecompressPVRTC((void *)(*(long *)(((unsigned char *)self) + 0x10) + (long)iVar18),iVar15,iVar14,
                                  pvVar7,false);
              iVar8 = 4;
            }
            goto LAB_008309f4;
          }
          goto LAB_00830900;
        }
        pCVar4 = (Configuration *)cocos2d_Configuration_getInstance();
        uVar5 = (decltype(uVar5))cocos2d_Configuration_supportsPVRTC(pCVar4);
        if ((uVar5 & 1) == 0) {
          iVar8 = iVar14 * iVar15 * 4;
          *(unsigned char *)((char *)((unsigned char *)self) + 0x28) = 0x1;
          *(int *)pIVar19 = iVar8;
          if (iVar14 * iVar15 < 0) {
            iVar8 = -1;
          }
          pvVar7 = operator_new__((long)iVar8,(nothrow_t *)PTR_nothrow_00bc58f0);
          *(void **)(((unsigned char *)pIVar19) + -8) = pvVar7;
          PVRTDecompressPVRTC((void *)(*(long *)(((unsigned char *)self) + 0x10) + (long)iVar18),iVar15,iVar14,pvVar7,
                              true);
          iVar8 = 2;
        }
        iVar3 = iVar15 + 7;
        if (-1 < iVar15) {
          iVar3 = iVar15;
        }
        iVar3 = iVar3 >> 3;
        iVar16 = iVar14 + 3;
        if (-1 < iVar14) {
          iVar16 = iVar14;
        }
        iVar16 = iVar16 >> 2;
        iVar9 = 0x20;
      }
      else if (uVar17 == 6) {
        pCVar4 = (Configuration *)cocos2d_Configuration_getInstance();
        uVar5 = (decltype(uVar5))cocos2d_Configuration_supportsETC(pCVar4);
        if ((uVar5 & 1) == 0) {
          *(unsigned char *)((char *)((unsigned char *)self) + 0x28) = 0x1;
          iVar3 = iVar14 * iVar15 * 3;
          *(int *)pIVar19 = iVar3;
          if (iVar14 * iVar15 < 0) {
            iVar3 = -1;
          }
          pvVar7 = operator_new__((long)iVar3,(nothrow_t *)PTR_nothrow_00bc58f0);
          *(void **)(((unsigned char *)pIVar19) + -8) = pvVar7;
          iVar3 = etc1_decode_image(*(long *)(((unsigned char *)self) + 0x10) + (long)iVar18,pvVar7,iVar15,iVar14,3,
                                    iVar15 * 3);
          if (iVar3 != 0) {
            return 0;
          }
        }
LAB_008309f4:
        iVar3 = iVar15 + 3;
        if (-1 < iVar15) {
          iVar3 = iVar15;
        }
        iVar16 = iVar14 + 3;
        if (-1 < iVar14) {
          iVar16 = iVar14;
        }
        iVar9 = 0x10;
        iVar3 = iVar3 >> 2;
        iVar16 = iVar16 >> 2;
      }
      else {
        if (uVar17 == 0x808080861726762) {
          pCVar4 = (Configuration *)cocos2d_Configuration_getInstance();
          uVar5 = (decltype(uVar5))cocos2d_Configuration_supportsBGRA8888(pCVar4);
          if ((uVar5 & 1) == 0) {
            return 0;
          }
        }
LAB_00830900:
        iVar9 = 1;
        iVar3 = iVar15;
        iVar16 = iVar14;
      }
      iVar9 = iVar9 * iVar8;
      if (iVar3 < 3) {
        iVar3 = 2;
      }
      if (iVar16 < 3) {
        iVar16 = 2;
      }
      iVar1 = iVar9 + 7;
      if (-1 < iVar9) {
        iVar1 = iVar9;
      }
      lift_store(&IVar2, (uint64_t)((*(uint64_t *)(((unsigned char *)self) + 0x28))));
      lVar13 = *(long *)(((unsigned char *)self) + 0x18) - (long)iVar18;
      lVar11 = (long)(iVar3 * (iVar1 >> 3) * iVar16);
      if (lVar13 <= lVar11) {
        lVar11 = lVar13;
      }
      if (lift_load(&IVar2, 0, 1) == (unsigned char)0x0) {
        lVar13 = *(long *)(((unsigned char *)self) + 0x10);
        *(int *)pIVar19 = (int)lVar11;
        *(long *)(((unsigned char *)pIVar19) + -8) = lVar13 + iVar18;
      }
      iVar18 = iVar18 + (int)lVar11;
      iVar15 = iVar15 >> 1;
      iVar14 = iVar14 >> 1;
      if (iVar15 < 2) {
        iVar15 = 1;
      }
      lVar6 = lVar6 + 1;
      if (iVar14 < 2) {
        iVar14 = 1;
      }
      pIVar19 = (Image *)(((unsigned char *)pIVar19) + 0x10);
    } while (lVar6 < *(int *)(((unsigned char *)self) + 0x138));
  }
  if (lift_load(&IVar2, 0, 1) != (unsigned char)0x0) {
    *(undefined8 *)(((unsigned char *)self) + 0x10) = *(undefined8 *)(((unsigned char *)self) + 0x38);
    *(long *)(((unsigned char *)self) + 0x18) = (long)*(int *)(((unsigned char *)self) + 0x40);
  }
  return 1;
}


static lift_fn_register lift_reg_cocos2d_Image_initWithPVRv3Data(0x7304e0UL, (void *)static_cast<undefined8 (*)(Image *, uchar *, long)>(&cocos2d_Image_initWithPVRv3Data));
