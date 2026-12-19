#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_0099f3fc(...) LIFT_C_LABEL("FUN_0099f3fc");
extern "C" ulong FUN_0099f594(long param_1,long param_2,int param_3,long param_4,int param_5) LIFT_C_LABEL("FUN_0099f594");
// FUN_009a1b44 @ 0x9a1b44

undefined8 FUN_009a1b44(long param_1,long *param_2) LIFT_C_LABEL("FUN_009a1b44");
undefined8 FUN_009a1b44(long param_1,long *param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined8 *puVar8;
  ulong uVar9;
  long lVar10;
  uint uVar11;
  ulong uVar12;
  code *pcVar13;
  undefined8 uVar14;
  long lVar15;
  long lVar16;
  long lVar17;
  long lVar18;
  int iVar19;
  int local_38;
  undefined8 local_28;
  undefined8 local_20;
  long local_18;
  uint local_10;
  long local_8;
  
  lVar16 = *(long *)(param_1 + 0x270);
  if ((*(int *)(param_1 + 0x174) == 0) || (*(int *)(lVar16 + 0x40) != 0)) {
LAB_009a1b7c:
    if (*(int *)(lVar16 + 0x3c) != 0) goto LAB_009a1bac;
  }
  else {
    iVar19 = *(int *)(lVar16 + 0x20);
    lVar17 = *(long *)(param_1 + 0x268);
    iVar7 = iVar19 + 7;
    if (-1 < iVar19) {
      iVar7 = iVar19;
    }
    pcVar13 = (code *)(*(void **)(lVar17 + 0x10));
    *(int *)(lVar17 + 0x24) = *(int *)(lVar17 + 0x24) + (iVar7 >> 3);
    *(undefined4 *)(lVar16 + 0x20) = 0;
    iVar7 = lift_fcall((unsigned long)((unsigned long)pcVar13));
    if (iVar7 == 0) {
      return 0;
    }
    if (0 < *(int *)(param_1 + 0x1c0)) {
      memset((void *)(lVar16 + 0x2c),0,((ulong)(*(int *)(param_1 + 0x1c0) - 1) + 1) * 4);
    }
    uVar4 = *(undefined4 *)(param_1 + 0x174);
    iVar7 = *(int *)(param_1 + 0x23c);
    *(undefined4 *)(lVar16 + 0x28) = 0;
    *(undefined4 *)(lVar16 + 0x40) = uVar4;
    if (iVar7 != 0) goto LAB_009a1b7c;
    *(undefined4 *)(lVar16 + 0x3c) = 0;
  }
  iVar7 = *(int *)(param_1 + 0x220);
  uVar3 = *(uint *)(param_1 + 0x228);
  lVar17 = *(long *)(param_1 + 0x230);
  if (*(int *)(lVar16 + 0x28) == 0) {
    puVar8 = (undefined8 *)(*(undefined8 **)(param_1 + 0x28));
    iVar19 = *(int *)(param_1 + 0x21c);
    local_28 = *puVar8;
    local_20 = puVar8[1];
    lVar18 = *param_2;
    lVar10 = *(long *)(lVar16 + 0x18);
    uVar11 = *(uint *)(lVar16 + 0x20);
    uVar12 = (ulong)uVar11;
    lVar15 = *(long *)(lVar16 + 0x68);
    local_38 = 0;
    local_8 = param_1;
    if (iVar7 < iVar19) {
LAB_009a1df0:
      *puVar8 = (undefined8)(local_28);
      puVar8[1] = (undefined8)(local_20);
      *(long *)(lVar16 + 0x18) = lVar10;
      *(uint *)(lVar16 + 0x20) = uVar11;
    }
    else {
      do {
        if ((int)uVar12 < 8) {
          iVar6 = FUN_0099f3fc(&local_28,lVar10,uVar12,0);
          if (iVar6 == 0) {
            return 0;
          }
          uVar12 = (ulong)local_10;
          lVar10 = local_18;
          if (7 < (int)local_10) goto LAB_009a1c68;
          uVar14 = 1;
LAB_009a1cb0:
          uVar5 = (decltype(uVar5))FUN_0099f594((long)(&local_28), (long)(lVar10), (int)(uVar12), (long)(lVar15), (int)(uVar14));
          if ((int)uVar5 < 0) {
            return 0;
          }
          lVar10 = local_18;
          uVar11 = local_10;
        }
        else {
LAB_009a1c68:
          uVar9 = lVar10 >> ((ulong)((int)uVar12 - 8) & 0x3f) & 0xff;
          iVar6 = *(int *)(lVar15 + (uVar9 + 0x48) * 4);
          if (iVar6 == 0) {
            uVar14 = 9;
            goto LAB_009a1cb0;
          }
          uVar5 = (uint)*(byte *)(lVar15 + uVar9 + 0x520);
          uVar11 = (int)uVar12 - iVar6;
        }
        uVar12 = (ulong)uVar11;
        uVar1 = uVar5 & 0xf;
        uVar2 = (int)uVar5 >> 4;
        if ((uVar5 & 0xf) == 0) {
          if (uVar2 != 0xf) {
            if (uVar2 != 0) {
              if ((int)uVar11 < (int)uVar2) {
                iVar7 = FUN_0099f3fc(&local_28,lVar10,uVar12,uVar2);
                if (iVar7 == 0) {
                  return 0;
                }
                lVar10 = local_18;
                uVar11 = local_10;
              }
              uVar11 = uVar11 - uVar2;
              puVar8 = (undefined8 *)(*(undefined8 **)(param_1 + 0x28));
              local_38 = (1 << (ulong)(uVar2 & 0x1f)) + -1 +
                         (*(uint *)(&DAT_00a6af50 + (long)(int)uVar2 * 4) &
                         (uint)(lVar10 >> ((ulong)uVar11 & 0x3f)));
              goto LAB_009a1df0;
            }
            break;
          }
          iVar19 = iVar19 + 0xf;
        }
        else {
          iVar19 = iVar19 + uVar2;
          if ((int)uVar11 < (int)uVar1) {
            iVar6 = FUN_0099f3fc(&local_28,lVar10,uVar12,uVar1);
            if (iVar6 == 0) {
              return 0;
            }
            lVar10 = local_18;
            uVar11 = local_10;
          }
          uVar12 = (ulong)(uVar11 - uVar1);
          uVar11 = *(uint *)(&DAT_00a6af50 + (long)(int)uVar1 * 4) &
                   (uint)(lVar10 >> (uVar12 & 0x3f));
          uVar5 = uVar11 - *(uint *)(&DAT_00a6af50 + (long)(int)uVar1 * 4);
          if (*(int *)(&DAT_00a6af50 + (long)(int)(uVar1 - 1) * 4) < (int)uVar11) {
            uVar5 = uVar11;
          }
          *(short *)(lVar18 + (long)*(int *)(lVar17 + (long)iVar19 * 4) * 2) =
               (short)(uVar5 << (ulong)(uVar3 & 0x1f));
        }
        uVar11 = (uint)uVar12;
        iVar19 = iVar19 + 1;
      } while (iVar19 <= iVar7);
      puVar8 = (undefined8 *)(*(undefined8 **)(param_1 + 0x28));
      *puVar8 = (undefined8)(local_28);
      puVar8[1] = (undefined8)(local_20);
      *(long *)(lVar16 + 0x18) = lVar10;
      *(uint *)(lVar16 + 0x20) = uVar11;
      local_38 = 0;
    }
  }
  else {
    local_38 = *(int *)(lVar16 + 0x28) + -1;
  }
  *(int *)(lVar16 + 0x28) = local_38;
LAB_009a1bac:
  *(int *)(lVar16 + 0x40) = *(int *)(lVar16 + 0x40) + -1;
  return 1;
}


static lift_fn_register lift_reg_FUN_009a1b44(0x8a1b44UL, (void *)static_cast<undefined8 (*)(long, long *)>(&FUN_009a1b44));
