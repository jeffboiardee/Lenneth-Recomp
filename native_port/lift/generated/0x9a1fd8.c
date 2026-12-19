#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_0099f3fc(...) LIFT_C_LABEL("FUN_0099f3fc");
extern "C" ulong FUN_0099f594(long param_1,long param_2,int param_3,long param_4,int param_5) LIFT_C_LABEL("FUN_0099f594");
// FUN_009a1fd8 @ 0x9a1fd8

undefined8 FUN_009a1fd8(long param_1,long param_2) LIFT_C_LABEL("FUN_009a1fd8");
undefined8 FUN_009a1fd8(long param_1,long param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined8 *puVar5;
  ulong uVar6;
  long lVar7;
  uint uVar8;
  ulong uVar9;
  code *pcVar10;
  uint uVar11;
  uint uVar12;
  long lVar13;
  undefined2 *puVar14;
  long lVar15;
  long lVar16;
  int iVar17;
  long lVar18;
  undefined8 uStack_40;
  undefined8 uStack_38;
  undefined4 uStack_30;
  undefined8 uStack_28;
  undefined8 uStack_20;
  long lStack_18;
  uint uStack_10;
  long lStack_8;
  
  lVar15 = *(long *)(param_1 + 0x270);
  uVar1 = *(uint *)(param_1 + 0x228);
  if ((*(int *)(param_1 + 0x174) == 0) || (*(int *)(lVar15 + 0x40) != 0)) {
LAB_009a2014:
    if (*(int *)(lVar15 + 0x3c) != 0) goto LAB_009a214c;
  }
  else {
    iVar2 = *(int *)(lVar15 + 0x20);
    lVar7 = *(long *)(param_1 + 0x268);
    iVar4 = iVar2 + 7;
    if (-1 < iVar2) {
      iVar4 = iVar2;
    }
    pcVar10 = (code *)(*(void **)(lVar7 + 0x10));
    *(int *)(lVar7 + 0x24) = *(int *)(lVar7 + 0x24) + (iVar4 >> 3);
    *(undefined4 *)(lVar15 + 0x20) = 0;
    iVar4 = lift_fcall((unsigned long)((unsigned long)pcVar10));
    if (iVar4 == 0) {
      return 0;
    }
    if (0 < *(int *)(param_1 + 0x1c0)) {
      memset((void *)(lVar15 + 0x2c),0,((ulong)(*(int *)(param_1 + 0x1c0) - 1) + 1) * 4);
    }
    uVar3 = *(undefined4 *)(param_1 + 0x174);
    iVar4 = *(int *)(param_1 + 0x23c);
    *(undefined4 *)(lVar15 + 0x28) = 0;
    *(undefined4 *)(lVar15 + 0x40) = uVar3;
    if (iVar4 != 0) goto LAB_009a2014;
    *(undefined4 *)(lVar15 + 0x3c) = 0;
  }
  puVar5 = (undefined8 *)(*(undefined8 **)(param_1 + 0x28));
  uStack_28 = *puVar5;
  uStack_40 = *(undefined8 *)(lVar15 + 0x28);
  uStack_20 = puVar5[1];
  uStack_30 = *(undefined4 *)(lVar15 + 0x38);
  lStack_8 = param_1;
  uStack_38 = *(undefined8 *)(lVar15 + 0x30);
  lVar7 = *(long *)(lVar15 + 0x18);
  uVar11 = *(uint *)(lVar15 + 0x20);
  uVar9 = (ulong)uVar11;
  if (0 < *(int *)(param_1 + 0x1f0)) {
    lVar18 = 0;
    do {
      puVar14 = (undefined2 *)(*(undefined2 **)(param_2 + lVar18 * 8));
      lVar16 = (long)*(int *)(param_1 + lVar18 * 4 + 500);
      lVar13 = *(long *)(lVar15 + (long)*(int *)(*(long *)(param_1 + lVar16 * 8 + 0x1c8) + 0x14) * 8
                        + 0x48);
      if ((int)uVar9 < 8) {
        iVar4 = FUN_0099f3fc(&uStack_28,lVar7,uVar9,0);
        if (iVar4 == 0) {
          return 0;
        }
        uVar9 = (ulong)uStack_10;
        lVar7 = lStack_18;
        if (7 < (int)uStack_10) goto LAB_009a2094;
        uVar11 = (decltype(uVar11))FUN_0099f594((long)(&uStack_28), (long)(lStack_18), (int)(uVar9), (long)(lVar13), (int)(1));
        if ((int)uVar11 < 0) {
          return 0;
        }
LAB_009a2194:
        lVar7 = lStack_18;
        uVar8 = uStack_10;
      }
      else {
LAB_009a2094:
        uVar6 = lVar7 >> ((ulong)((int)uVar9 - 8) & 0x3f) & 0xff;
        iVar4 = *(int *)(lVar13 + (uVar6 + 0x48) * 4);
        if (iVar4 == 0) {
          uVar11 = (decltype(uVar11))FUN_0099f594((long)(&uStack_28), (long)(lVar7), (int)(uVar9), (long)(lVar13), (int)(9));
          if ((int)uVar11 < 0) {
            return 0;
          }
          goto LAB_009a2194;
        }
        uVar11 = (uint)*(byte *)(lVar13 + uVar6 + 0x520);
        uVar8 = (int)uVar9 - iVar4;
      }
      uVar9 = (ulong)uVar8;
      uVar12 = 0;
      if (uVar11 != 0) {
        if ((int)uVar8 < (int)uVar11) {
          iVar4 = FUN_0099f3fc(&uStack_28,lVar7,uVar9,uVar11);
          if (iVar4 == 0) {
            return 0;
          }
          lVar7 = lStack_18;
          uVar8 = uStack_10;
        }
        uVar9 = (ulong)(uVar8 - uVar11);
        uVar8 = *(uint *)(&DAT_00a6af50 + (long)(int)uVar11 * 4) & (uint)(lVar7 >> (uVar9 & 0x3f));
        uVar12 = uVar8 - *(uint *)(&DAT_00a6af50 + (long)(int)uVar11 * 4);
        if (*(int *)(&DAT_00a6af50 + (long)(int)(uVar11 - 1) * 4) < (int)uVar8) {
          uVar12 = uVar8;
        }
      }
      uVar11 = (uint)uVar9;
      lVar16 = lVar16 * 4;
      iVar2 = *(int *)(param_1 + 0x1f0);
      iVar17 = (int)lVar18;
      lVar18 = lVar18 + 1;
      iVar4 = uVar12 + *(int *)((long)&uStack_40 + lVar16 + 4);
      *(int *)((long)&uStack_40 + lVar16 + 4) = iVar4;
      *puVar14 = (short)(iVar4 << (ulong)(uVar1 & 0x1f));
    } while (iVar17 + 1 < iVar2);
    puVar5 = (undefined8 *)(*(undefined8 **)(param_1 + 0x28));
  }
  *puVar5 = (undefined8)(uStack_28);
  puVar5[1] = (undefined8)(uStack_20);
  *(uint *)(lVar15 + 0x20) = uVar11;
  *(long *)(lVar15 + 0x18) = lVar7;
  *(undefined4 *)(lVar15 + 0x38) = uStack_30;
  *(undefined8 *)(lVar15 + 0x28) = uStack_40;
  *(undefined8 *)(lVar15 + 0x30) = uStack_38;
LAB_009a214c:
  *(int *)(lVar15 + 0x40) = *(int *)(lVar15 + 0x40) + -1;
  return 1;
}


static lift_fn_register lift_reg_FUN_009a1fd8(0x8a1fd8UL, (void *)static_cast<undefined8 (*)(long, long)>(&FUN_009a1fd8));
