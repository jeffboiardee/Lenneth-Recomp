#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_0099f3fc(...) LIFT_C_LABEL("FUN_0099f3fc");
extern "C" ulong FUN_0099f594(long param_1,long param_2,int param_3,long param_4,int param_5) LIFT_C_LABEL("FUN_0099f594");
// FUN_009a279c @ 0x9a279c

undefined8 FUN_009a279c(long param_1,long param_2) LIFT_C_LABEL("FUN_009a279c");
undefined8 FUN_009a279c(long param_1,long param_2)

{
  long lVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined8 *puVar7;
  ulong uVar8;
  long lVar9;
  uint uVar10;
  ulong uVar11;
  code *pcVar12;
  undefined8 uVar13;
  long lVar14;
  long lVar15;
  undefined2 *puVar16;
  long lVar17;
  uint uVar18;
  uint uVar19;
  long lStack_50;
  long *plStack_48;
  undefined8 uStack_40;
  undefined8 uStack_38;
  undefined4 uStack_30;
  undefined8 uStack_28;
  undefined8 uStack_20;
  long lStack_18;
  uint uStack_10;
  long lStack_8;
  
  lVar15 = *(long *)(param_1 + 0x270);
  if ((*(int *)(param_1 + 0x174) == 0) || (*(int *)(lVar15 + 0x40) != 0)) {
LAB_009a27d4:
    if (*(int *)(lVar15 + 0x3c) != 0) goto LAB_009a2a50;
  }
  else {
    iVar3 = *(int *)(lVar15 + 0x20);
    lVar9 = *(long *)(param_1 + 0x268);
    iVar6 = iVar3 + 7;
    if (-1 < iVar3) {
      iVar6 = iVar3;
    }
    pcVar12 = (code *)(*(void **)(lVar9 + 0x10));
    *(int *)(lVar9 + 0x24) = *(int *)(lVar9 + 0x24) + (iVar6 >> 3);
    *(undefined4 *)(lVar15 + 0x20) = 0;
    iVar6 = lift_fcall((unsigned long)((unsigned long)pcVar12));
    if (iVar6 == 0) {
      return 0;
    }
    if (0 < *(int *)(param_1 + 0x1c0)) {
      memset((void *)(lVar15 + 0x2c),0,((ulong)(*(int *)(param_1 + 0x1c0) - 1) + 1) * 4);
    }
    uVar2 = *(undefined4 *)(param_1 + 0x174);
    iVar6 = *(int *)(param_1 + 0x23c);
    *(undefined4 *)(lVar15 + 0x28) = 0;
    *(undefined4 *)(lVar15 + 0x40) = uVar2;
    if (iVar6 != 0) goto LAB_009a27d4;
    *(undefined4 *)(lVar15 + 0x3c) = 0;
  }
  puVar7 = (undefined8 *)(*(undefined8 **)(param_1 + 0x28));
  lVar17 = *(long *)(param_1 + 0x230);
  uStack_28 = *puVar7;
  uStack_40 = *(undefined8 *)(lVar15 + 0x28);
  uStack_38 = *(undefined8 *)(lVar15 + 0x30);
  uStack_20 = puVar7[1];
  uStack_30 = *(undefined4 *)(lVar15 + 0x38);
  iVar6 = *(int *)(param_1 + 0x238);
  lVar9 = *(long *)(lVar15 + 0x18);
  uVar18 = *(uint *)(lVar15 + 0x20);
  uVar11 = (ulong)uVar18;
  if (0 < *(int *)(param_1 + 0x1f0)) {
    plStack_48 = (long *)(lVar15 + 0xb0);
    lStack_50 = 0;
    lStack_8 = param_1;
    do {
      puVar16 = (undefined2 *)(*(undefined2 **)(param_2 + lStack_50 * 8));
      lVar14 = *plStack_48;
      if ((int)uVar11 < 8) {
        iVar3 = FUN_0099f3fc(&uStack_28,lVar9,uVar11,0);
        if (iVar3 == 0) {
          return 0;
        }
        uVar11 = (ulong)uStack_10;
        lVar9 = lStack_18;
        if (7 < (int)uStack_10) goto LAB_009a2860;
        uVar13 = 1;
LAB_009a2bc0:
        uVar18 = (decltype(uVar18))FUN_0099f594((long)(&uStack_28), (long)(lVar9), (int)(uVar11), (long)(lVar14), (int)(uVar13));
        if ((int)uVar18 < 0) {
          return 0;
        }
        lVar9 = lStack_18;
        uVar10 = uStack_10;
      }
      else {
LAB_009a2860:
        uVar8 = lVar9 >> ((ulong)((int)uVar11 - 8) & 0x3f) & 0xff;
        iVar3 = *(int *)(lVar14 + (uVar8 + 0x48) * 4);
        if (iVar3 == 0) {
          uVar13 = 9;
          goto LAB_009a2bc0;
        }
        uVar18 = (uint)*(byte *)(lVar14 + uVar8 + 0x520);
        uVar10 = (int)uVar11 - iVar3;
      }
      uVar11 = (ulong)uVar10;
      lVar14 = plStack_48[10];
      iVar3 = *(int *)(lVar15 + lStack_50 * 4 + 0x150);
      if (iVar3 == 0) {
        if (uVar18 == 0) {
          iVar5 = 1;
        }
        else {
          if ((int)uVar10 < (int)uVar18) {
            iVar3 = FUN_0099f3fc(&uStack_28,lVar9,uVar11,uVar18);
            if (iVar3 == 0) {
              return 0;
            }
            lVar9 = lStack_18;
            uVar10 = uStack_10;
          }
          uVar11 = (ulong)(uVar10 - uVar18);
          iVar5 = 1;
        }
      }
      else {
        uVar19 = 0;
        if (uVar18 != 0) {
          if ((int)uVar10 < (int)uVar18) {
            iVar5 = FUN_0099f3fc(&uStack_28,lVar9,uVar11,uVar18);
            if (iVar5 == 0) {
              return 0;
            }
            lVar9 = lStack_18;
            uVar10 = uStack_10;
          }
          uVar11 = (ulong)(uVar10 - uVar18);
          uVar10 = *(uint *)(&DAT_00a6af50 + (long)(int)uVar18 * 4) &
                   (uint)(lVar9 >> (uVar11 & 0x3f));
          uVar19 = uVar10 - *(uint *)(&DAT_00a6af50 + (long)(int)uVar18 * 4);
          if (*(int *)(&DAT_00a6af50 + (long)(int)(uVar18 - 1) * 4) < (int)uVar10) {
            uVar19 = uVar10;
          }
        }
        lVar1 = (long)*(int *)(param_1 + lStack_50 * 4 + 500) * 4;
        iVar5 = uVar19 + *(int *)((long)&uStack_40 + lVar1 + 4);
        *(int *)((long)&uStack_40 + lVar1 + 4) = iVar5;
        *puVar16 = (short)iVar5;
        iVar5 = 1;
        if (1 < iVar3) {
LAB_009a294c:
          do {
            if ((int)uVar11 < 8) {
              iVar4 = FUN_0099f3fc(&uStack_28,lVar9,uVar11,0);
              if (iVar4 == 0) {
                return 0;
              }
              uVar11 = (ulong)uStack_10;
              lVar9 = lStack_18;
              if (7 < (int)uStack_10) goto LAB_009a2954;
              uVar13 = 1;
LAB_009a2adc:
              uVar18 = (decltype(uVar18))FUN_0099f594((long)(&uStack_28), (long)(lVar9), (int)(uVar11), (long)(lVar14), (int)(uVar13));
              if ((int)uVar18 < 0) {
                return 0;
              }
              lVar9 = lStack_18;
              uVar10 = uStack_10;
            }
            else {
LAB_009a2954:
              uVar8 = lVar9 >> ((ulong)((int)uVar11 - 8) & 0x3f) & 0xff;
              iVar4 = *(int *)(lVar14 + (uVar8 + 0x48) * 4);
              if (iVar4 == 0) {
                uVar13 = 9;
                goto LAB_009a2adc;
              }
              uVar18 = (uint)*(byte *)(lVar14 + uVar8 + 0x520);
              uVar10 = (int)uVar11 - iVar4;
            }
            uVar11 = (ulong)uVar10;
            uVar19 = uVar18 & 0xf;
            if ((uVar18 & 0xf) == 0) {
              if ((int)uVar18 >> 4 != 0xf) goto LAB_009a29f8;
              iVar5 = iVar5 + 0x10;
              if (iVar3 <= iVar5) break;
              goto LAB_009a294c;
            }
            iVar4 = iVar5 + ((int)uVar18 >> 4);
            if ((int)uVar10 < (int)uVar19) {
              iVar5 = FUN_0099f3fc(&uStack_28,lVar9,uVar11,uVar19);
              if (iVar5 == 0) {
                return 0;
              }
              lVar9 = lStack_18;
              uVar10 = uStack_10;
            }
            uVar11 = (ulong)(uVar10 - uVar19);
            iVar5 = iVar4 + 1;
            uVar18 = *(uint *)(&DAT_00a6af50 + (long)(int)uVar19 * 4) &
                     (uint)(lVar9 >> (uVar11 & 0x3f));
            uVar10 = uVar18 - *(uint *)(&DAT_00a6af50 + (long)(int)uVar19 * 4);
            if (*(int *)(&DAT_00a6af50 + (long)(int)(uVar19 - 1) * 4) < (int)uVar18) {
              uVar10 = uVar18;
            }
            puVar16[*(int *)(lVar17 + (long)iVar4 * 4)] = (short)uVar10;
          } while (iVar5 < iVar3);
        }
      }
joined_r0x009a29a0:
      if (iVar5 <= iVar6) {
        if ((int)uVar11 < 8) {
          iVar3 = FUN_0099f3fc(&uStack_28,lVar9,uVar11,0);
          if (iVar3 == 0) {
            return 0;
          }
          uVar11 = (ulong)uStack_10;
          lVar9 = lStack_18;
          if (7 < (int)uStack_10) goto LAB_009a29ac;
          uVar18 = (decltype(uVar18))FUN_0099f594((long)(&uStack_28), (long)(lStack_18), (int)(uVar11), (long)(lVar14), (int)(1));
          if ((int)uVar18 < 0) {
            return 0;
          }
LAB_009a2ac8:
          lVar9 = lStack_18;
          uVar10 = uStack_10;
        }
        else {
LAB_009a29ac:
          uVar8 = lVar9 >> ((ulong)((int)uVar11 - 8) & 0x3f) & 0xff;
          iVar3 = *(int *)(lVar14 + (uVar8 + 0x48) * 4);
          if (iVar3 == 0) {
            uVar18 = (decltype(uVar18))FUN_0099f594((long)(&uStack_28), (long)(lVar9), (int)(uVar11), (long)(lVar14), (int)(9));
            if ((int)uVar18 < 0) {
              return 0;
            }
            goto LAB_009a2ac8;
          }
          uVar18 = (uint)*(byte *)(lVar14 + uVar8 + 0x520);
          uVar10 = (int)uVar11 - iVar3;
        }
        uVar11 = (ulong)uVar10;
        uVar19 = uVar18 & 0xf;
        if ((uVar18 & 0xf) == 0) {
          if ((int)uVar18 >> 4 != 0xf) goto LAB_009a29f8;
          iVar5 = iVar5 + 0x10;
        }
        else {
          if ((int)uVar10 < (int)uVar19) {
            iVar3 = FUN_0099f3fc(&uStack_28,lVar9,uVar11,uVar19);
            if (iVar3 == 0) {
              return 0;
            }
            uVar10 = uStack_10 - uVar19;
            lVar9 = lStack_18;
          }
          else {
            uVar10 = uVar10 - uVar19;
          }
          uVar11 = (ulong)uVar10;
          iVar5 = iVar5 + ((int)uVar18 >> 4) + 1;
        }
        goto joined_r0x009a29a0;
      }
LAB_009a29f8:
      uVar18 = (uint)uVar11;
      iVar3 = (int)lStack_50;
      plStack_48 = (long *)(plStack_48 + 1);
      lStack_50 = lStack_50 + 1;
    } while (iVar3 + 1 < *(int *)(param_1 + 0x1f0));
    puVar7 = (undefined8 *)(*(undefined8 **)(param_1 + 0x28));
  }
  *puVar7 = (undefined8)(uStack_28);
  puVar7[1] = (undefined8)(uStack_20);
  *(uint *)(lVar15 + 0x20) = uVar18;
  *(long *)(lVar15 + 0x18) = lVar9;
  *(undefined4 *)(lVar15 + 0x38) = uStack_30;
  *(undefined8 *)(lVar15 + 0x28) = uStack_40;
  *(undefined8 *)(lVar15 + 0x30) = uStack_38;
LAB_009a2a50:
  *(int *)(lVar15 + 0x40) = *(int *)(lVar15 + 0x40) + -1;
  return 1;
}


static lift_fn_register lift_reg_FUN_009a279c(0x8a279cUL, (void *)static_cast<undefined8 (*)(long, long)>(&FUN_009a279c));
