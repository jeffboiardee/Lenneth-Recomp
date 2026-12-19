#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
extern "C" int PVRTDecompressPVRTC(void *param_1,int param_2,int param_3,void *param_4,bool param_5);
// initWithPVRv2Data @ 0x83008c

/* cocos2d_Image_initWithPVRv2Data(unsigned char const*, long) */

undefined8 __thiscall cocos2d_Image_initWithPVRv2Data(Image *self,uchar *param_1,long param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined *puVar5;
  bool bVar6;
  int iVar7;
  int iVar8;
  size_t sVar9;
  Configuration *pCVar10;
  ulong uVar11;
  long lVar12;
  void *pvVar13;
  int iVar14;
  undefined8 *puVar15;
  long lVar16;
  undefined8 *puVar17;
  long lVar18;
  int iVar19;
  int iVar20;
  int iVar21;
  int iVar22;
  
  sVar9 = __strlen_chk(&DAT_00a43bd2,5);
  iVar7 = memcmp(param_1 + 0x2c,&DAT_00a43bd2,sVar9);
  if (iVar7 != 0) {
    return 0;
  }
  pCVar10 = (Configuration *)cocos2d_Configuration_getInstance();
  (*(uint64_t *)(((unsigned char *)self) + 0x13c)) = lift_load(&DAT_00d874d0, 0, 8);
  uVar3 = *(uint *)(param_1 + 0x10);
  uVar11 = (decltype(uVar11))cocos2d_Configuration_supportsNPOT(pCVar10);
  if ((uVar11 & 1) == 0) {
    iVar7 = *(int *)(param_1 + 8);
    iVar8 = cocos2d_ccNextPOT(iVar7);
    if (iVar7 != iVar8) {
      return 0;
    }
    iVar7 = *(int *)(param_1 + 4);
    iVar8 = cocos2d_ccNextPOT(iVar7);
    if (iVar7 != iVar8) {
      return 0;
    }
  }
  if ((undefined8 *)lift_load(&DAT_00d873c8, 0, 8) == (undefined8 *)0x0) {
    return 0;
  }
  puVar17 = (undefined8 *)(&DAT_00d873c8);
  puVar15 = (decltype(puVar15))lift_load(&DAT_00d873c8, 0, 8);
  do {
    bVar6 = (uint)*(byte *)((long)puVar15 + 0x1c) < (uVar3 & 0xff);
    if (!bVar6) {
      puVar17 = (undefined8 *)(puVar15);
    }
    puVar15 = (undefined8 *)puVar15[bVar6];
  } while (puVar15 != (undefined8 *)0x0);
  if ((undefined8 **)puVar17 == (undefined8 **)&DAT_00d873c8) {
    return 0;
  }
  if ((uVar3 & 0xff) < (uint)*(byte *)((long)puVar17 + 0x1c)) {
    return 0;
  }
  lVar12 = (decltype(lVar12))cocos2d_Texture2D_getPixelFormatInfoMap();
  puVar17 = (decltype(puVar17))lift_load(&DAT_00d873c8, 0, 8);
  if ((undefined8 *)lift_load(&DAT_00d873c8, 0, 8) != (undefined8 *)0x0) {
    do {
      while ((uVar3 & 0xff) < (uint)*(byte *)((long)puVar17 + 0x1c)) {
        puVar17 = (undefined8 *)*puVar17;
        if (puVar17 == (undefined8 *)0x0) goto LAB_008304d4;
      }
      if ((uVar3 & 0xff) <= (uint)*(byte *)((long)puVar17 + 0x1c)) goto LAB_008301c4;
      puVar17 = (undefined8 *)puVar17[1];
    } while (puVar17 != (undefined8 *)0x0);
LAB_008304d4:
                    /* WARNING: Subroutine does not return */
    FUN_003ea158("map::at:  key not found");
  }
LAB_008301c4:
  if (puVar17 == (undefined8 *)0x0) goto LAB_008304d4;
  iVar7 = *(int *)(puVar17 + 4);
  if (iVar7 - 10U < 4) {
    pCVar10 = (Configuration *)cocos2d_Configuration_getInstance();
    uVar11 = (decltype(uVar11))cocos2d_Configuration_supportsPVRTC(pCVar10);
    if ((uVar11 & 1) == 0) {
      iVar7 = 2;
    }
LAB_008301ec:
    lVar16 = *(long *)(lVar12 + 8);
  }
  else {
    if (iVar7 != 0xe) goto LAB_008301ec;
    pCVar10 = (Configuration *)cocos2d_Configuration_getInstance();
    uVar11 = (decltype(uVar11))cocos2d_Configuration_supportsETC(pCVar10);
    iVar7 = 0xe;
    if ((uVar11 & 1) == 0) {
      iVar7 = 3;
    }
    lVar16 = *(long *)(lVar12 + 8);
  }
  if (lVar16 != 0) {
    lVar18 = lVar12 + 8;
    do {
      if (iVar7 <= *(int *)(lVar16 + 0x1c)) {
        lVar18 = lVar16;
      }
      lVar16 = *(long *)(lVar16 + (ulong)(*(int *)(lVar16 + 0x1c) < iVar7) * 8);
    } while (lVar16 != 0);
    if ((lVar18 != lVar12 + 8) && (*(int *)(lVar18 + 0x1c) <= iVar7)) goto LAB_00830254;
  }
  lVar18 = lVar12 + 8;
LAB_00830254:
  lVar12 = (decltype(lVar12))cocos2d_Texture2D_getPixelFormatInfoMap();
  if (lVar18 == lVar12 + 8) {
    return 0;
  }
  sVar9 = param_2 - 0x34;
  *(undefined4 *)(((unsigned char *)self) + 0x30) = *(undefined4 *)(lVar18 + 0x1c);
  iVar22 = *(int *)(lVar18 + 0x2c);
  *(undefined4 *)(((unsigned char *)self) + 0x138) = 0;
  iVar7 = *(int *)(param_1 + 8);
  *(int *)(((unsigned char *)self) + 0x20) = iVar7;
  iVar8 = *(int *)(param_1 + 4);
  *(int *)(((unsigned char *)self) + 0x24) = iVar8;
  iVar4 = *(int *)(param_1 + 0x14);
  *(size_t *)(((unsigned char *)self) + 0x18) = sVar9;
  pvVar13 = malloc(sVar9);
  *(void **)(((unsigned char *)self) + 0x10) = pvVar13;
  memcpy(pvVar13,param_1 + 0x34,sVar9);
  puVar5 = (decltype(puVar5))lift_load(&PTR_nothrow_00bc58f0, 0, 8);
  if (0 < iVar4) {
    iVar19 = 0;
    do {
      uVar1 = uVar3 & 0xff;
      if (uVar1 == 0x1a) {
        pCVar10 = (Configuration *)cocos2d_Configuration_getInstance();
        uVar11 = (decltype(uVar11))cocos2d_Configuration_supportsBGRA8888(pCVar10);
        if ((uVar11 & 1) == 0) {
          return 0;
        }
LAB_00830464:
        iVar14 = 1;
        iVar20 = iVar7;
        iVar21 = iVar8;
      }
      else if (uVar1 == 0x19) {
        pCVar10 = (Configuration *)cocos2d_Configuration_getInstance();
        uVar11 = (decltype(uVar11))cocos2d_Configuration_supportsPVRTC(pCVar10);
        if ((uVar11 & 1) == 0) {
          iVar20 = *(int *)(((unsigned char *)self) + 0x138);
          *(unsigned char *)((char *)((unsigned char *)self) + 0x28) = 0x1;
          iVar21 = iVar8 * iVar7 * 4;
          iVar22 = iVar21;
          if (iVar8 * iVar7 < 0) {
            iVar22 = -1;
          }
          *(int *)(((unsigned char *)self) + (long)iVar20 * 0x10 + 0x38 + 8) = iVar21;
          pvVar13 = operator_new__((long)iVar22,(nothrow_t *)puVar5);
          *(void **)(((unsigned char *)self) + (long)iVar20 * 0x10 + 0x38) = pvVar13;
          PVRTDecompressPVRTC((void *)(*(long *)(((unsigned char *)self) + 0x10) + (long)iVar19),iVar7,iVar8,
                              *(void **)(((unsigned char *)self) + (long)*(int *)(((unsigned char *)self) + 0x138) * 0x10 + 0x38),false);
          iVar22 = 4;
        }
        iVar20 = iVar7 + 3;
        if (-1 < iVar7) {
          iVar20 = iVar7;
        }
        iVar20 = iVar20 >> 2;
        iVar21 = iVar8 + 3;
        if (-1 < iVar8) {
          iVar21 = iVar8;
        }
        iVar21 = iVar21 >> 2;
        iVar14 = 0x10;
      }
      else {
        if (uVar1 != 0x18) goto LAB_00830464;
        pCVar10 = (Configuration *)cocos2d_Configuration_getInstance();
        uVar11 = (decltype(uVar11))cocos2d_Configuration_supportsPVRTC(pCVar10);
        if ((uVar11 & 1) == 0) {
          iVar20 = *(int *)(((unsigned char *)self) + 0x138);
          *(unsigned char *)((char *)((unsigned char *)self) + 0x28) = 0x1;
          iVar21 = iVar8 * iVar7 * 4;
          iVar22 = iVar21;
          if (iVar8 * iVar7 < 0) {
            iVar22 = -1;
          }
          *(int *)(((unsigned char *)self) + (long)iVar20 * 0x10 + 0x38 + 8) = iVar21;
          pvVar13 = operator_new__((long)iVar22,(nothrow_t *)puVar5);
          *(void **)(((unsigned char *)self) + (long)iVar20 * 0x10 + 0x38) = pvVar13;
          PVRTDecompressPVRTC((void *)(*(long *)(((unsigned char *)self) + 0x10) + (long)iVar19),iVar7,iVar8,
                              *(void **)(((unsigned char *)self) + (long)*(int *)(((unsigned char *)self) + 0x138) * 0x10 + 0x38),true);
          iVar22 = 2;
        }
        iVar20 = iVar7 + 7;
        if (-1 < iVar7) {
          iVar20 = iVar7;
        }
        iVar21 = iVar8 + 3;
        if (-1 < iVar8) {
          iVar21 = iVar8;
        }
        iVar14 = 0x20;
        iVar20 = iVar20 >> 3;
        iVar21 = iVar21 >> 2;
      }
      if (iVar20 < 3) {
        iVar20 = 2;
      }
      iVar14 = iVar22 * iVar14;
      if (iVar21 < 3) {
        iVar21 = 2;
      }
      iVar2 = iVar14 + 7;
      if (-1 < iVar14) {
        iVar2 = iVar14;
      }
      iVar20 = iVar21 * iVar20 * (iVar2 >> 3);
      if (iVar4 - iVar19 <= iVar20) {
        iVar20 = iVar4 - iVar19;
      }
      if ((*(uint64_t *)(((unsigned char *)self) + 0x28)) == 0) {
        *(long *)(((unsigned char *)self) + (long)*(int *)(((unsigned char *)self) + 0x138) * 0x10 + 0x38) =
             *(long *)(((unsigned char *)self) + 0x10) + (long)iVar19;
        iVar21 = *(int *)(((unsigned char *)self) + 0x138);
        *(int *)(((unsigned char *)self) + (long)iVar21 * 0x10 + 0x40) = iVar20;
      }
      else {
        iVar21 = *(int *)(((unsigned char *)self) + 0x138);
      }
      iVar19 = iVar20 + iVar19;
      iVar7 = iVar7 >> 1;
      iVar8 = iVar8 >> 1;
      if (iVar7 < 2) {
        iVar7 = 1;
      }
      if (iVar8 < 2) {
        iVar8 = 1;
      }
      *(int *)(((unsigned char *)self) + 0x138) = iVar21 + 1;
    } while (iVar19 < iVar4);
  }
  if ((*(uint64_t *)(((unsigned char *)self) + 0x28)) != 0) {
    *(undefined8 *)(((unsigned char *)self) + 0x10) = *(undefined8 *)(((unsigned char *)self) + 0x38);
    *(long *)(((unsigned char *)self) + 0x18) = (long)*(int *)(((unsigned char *)self) + 0x40);
  }
  return 1;
}


static lift_fn_register lift_reg_cocos2d_Image_initWithPVRv2Data(0x73008cUL, (void *)static_cast<undefined8 (*)(Image *, uchar *, long)>(&cocos2d_Image_initWithPVRv2Data));
