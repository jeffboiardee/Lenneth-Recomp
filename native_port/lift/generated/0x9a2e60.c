#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_009a2e60 @ 0x9a2e60

void FUN_009a2e60(long param_1,undefined8 param_2,uint *param_3,uint param_4) LIFT_C_LABEL("FUN_009a2e60");
void FUN_009a2e60(long param_1,undefined8 param_2,uint *param_3,uint param_4)

{
  undefined8 *puVar1;
  ulong uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  undefined8 *puVar11;
  uint uVar12;
  undefined8 *puVar13;
  long lVar14;
  long lVar15;
  int iVar16;
  int iVar17;
  long lVar18;
  long lVar19;
  undefined8 uVar20;
  long lVar21;
  long lVar22;
  long lVar23;
  
  lVar22 = *(long *)(param_1 + 0x248);
  if (*(int *)(lVar22 + 0x60) == 0) {
    iVar9 = lift_icall((void *)(*(long *)(param_1 + 0x250) + 0x18), param_1,*(undefined8 *)(lVar22 + (long)*(int *)(lVar22 + 0x78) * 8 + 0x68));
    if (iVar9 == 0) {
      return;
    }
    *(undefined4 *)(lVar22 + 0x60) = 1;
    *(int *)(lVar22 + 0x84) = *(int *)(lVar22 + 0x84) + 1;
    iVar9 = *(int *)(lVar22 + 0x7c);
  }
  else {
    iVar9 = *(int *)(lVar22 + 0x7c);
  }
  if (iVar9 == 1) {
    iVar9 = *(int *)(lVar22 + 0x80);
  }
  else {
    if (iVar9 == 2) {
      lift_icall((void *)(*(long *)(param_1 + 600) + 8), param_1,*(undefined8 *)(lVar22 + (long)*(int *)(lVar22 + 0x78) * 8 + 0x68),
                 lVar22 + 100,*(undefined4 *)(lVar22 + 0x80),param_2,param_3,param_4);
      if (*(uint *)(lVar22 + 100) < *(uint *)(lVar22 + 0x80)) {
        return;
      }
      *(undefined4 *)(lVar22 + 0x7c) = 0;
      if (param_4 <= *param_3) {
        return;
      }
    }
    else if (iVar9 != 0) {
      return;
    }
    iVar17 = *(int *)(param_1 + 0x1ac);
    iVar16 = *(int *)(param_1 + 0x1b0);
    iVar9 = iVar17 + -1;
    *(undefined4 *)(lVar22 + 100) = 0;
    *(int *)(lVar22 + 0x80) = iVar9;
    if (*(int *)(lVar22 + 0x84) == iVar16) {
      iVar16 = *(int *)(param_1 + 0x38);
      lVar18 = *(long *)(param_1 + 0x248);
      lVar23 = *(long *)(param_1 + 0x130);
      if (0 < iVar16) {
        iVar6 = *(int *)(lVar18 + 0x78);
        lVar15 = 0;
        iVar9 = 0;
        do {
          uVar5 = *(int *)(lVar23 + 0xc) * *(int *)(lVar23 + 0x28);
          uVar8 = 0;
          if (uVar5 != 0) {
            uVar8 = *(uint *)(lVar23 + 0x30) / uVar5;
          }
          uVar8 = *(uint *)(lVar23 + 0x30) - uVar8 * uVar5;
          iVar4 = 0;
          if (iVar17 != 0) {
            iVar4 = (int)uVar5 / iVar17;
          }
          if (uVar8 == 0) {
            uVar8 = uVar5;
          }
          if (iVar9 == 0) {
            iVar7 = 0;
            if (iVar4 != 0) {
              iVar7 = (int)(uVar8 - 1) / iVar4;
            }
            *(int *)(lVar18 + 0x80) = iVar7 + 1;
          }
          uVar5 = iVar4 * 2;
          lVar14 = *(long *)(*(long *)(lVar18 + ((long)iVar6 + 0xc) * 8 + 8) + lVar15);
          if (0 < (int)uVar5) {
            lVar21 = (long)(int)uVar8;
            lVar19 = lVar21 * 8 + -8;
            uVar2 = lVar14 + lVar21 * 8;
            if ((int)uVar5 < 0xe) {
              lVar21 = 0;
              do {
                *(undefined8 *)(uVar2 + lVar21 * 8) = *(undefined8 *)(lVar14 + lVar19);
                lVar21 = lVar21 + 1;
              } while ((int)lVar21 < (int)uVar5);
            }
            else {
              uVar10 = (uint)(uVar2 >> 3) & 1;
              uVar3 = uVar5;
              if (uVar10 < uVar5) {
                uVar3 = uVar10;
              }
              if (uVar3 != 0) {
                *(undefined8 *)(lVar14 + lVar21 * 8) = *(undefined8 *)(lVar14 + lVar19);
              }
              uVar20 = *(undefined8 *)(lVar14 + lVar19);
              uVar10 = ((uVar5 - uVar3) - 2 >> 1) + 1;
              uVar12 = 0;
              iVar4 = uVar10 * 2;
              puVar11 = (undefined8 *)(lVar14 + (lVar21 + (ulong)uVar3) * 8);
              do {
                puVar11[1] = (undefined8)(uVar20);
                *puVar11 = (undefined8)(uVar20);
                uVar12 = uVar12 + 1;
                puVar11 = (undefined8 *)(puVar11 + 2);
              } while (uVar12 < uVar10);
              if (iVar4 != uVar5 - uVar3) {
                *(undefined8 *)(lVar14 + (long)(int)(uVar8 + iVar4 + (uint)(uVar3 != 0)) * 8) =
                     *(undefined8 *)(lVar14 + lVar19);
              }
            }
          }
          iVar9 = iVar9 + 1;
          lVar23 = lVar23 + 0x60;
          lVar15 = lVar15 + 8;
        } while (iVar9 != iVar16);
        iVar9 = *(int *)(lVar22 + 0x80);
      }
    }
    *(undefined4 *)(lVar22 + 0x7c) = 1;
  }
  lift_icall((void *)(*(long *)(param_1 + 600) + 8), param_1,*(undefined8 *)(lVar22 + (long)*(int *)(lVar22 + 0x78) * 8 + 0x68),lVar22 + 100
             ,iVar9,param_2,param_3,param_4);
  if (*(uint *)(lVar22 + 100) < *(uint *)(lVar22 + 0x80)) {
    return;
  }
  if (*(int *)(lVar22 + 0x84) == 1) {
    lVar18 = *(long *)(param_1 + 0x248);
    iVar9 = *(int *)(param_1 + 0x1ac);
    lVar23 = *(long *)(param_1 + 0x130);
    if (*(int *)(param_1 + 0x38) < 1) {
      iVar17 = iVar9 + 1;
      iVar16 = iVar9 + 2;
    }
    else {
      iVar17 = iVar9 + 1;
      iVar16 = iVar9 + 2;
      lVar15 = 0;
      lVar14 = lVar23 + ((ulong)(*(int *)(param_1 + 0x38) - 1) + 1) * 0x60;
      do {
        puVar11 = (undefined8 *)(*(undefined8 **)(*(long *)(lVar18 + 0x68) + lVar15));
        puVar13 = (undefined8 *)(*(undefined8 **)(*(long *)(lVar18 + 0x70) + lVar15));
        iVar6 = 0;
        if (iVar9 != 0) {
          iVar6 = (*(int *)(lVar23 + 0xc) * *(int *)(lVar23 + 0x28)) / iVar9;
        }
        if (0 < iVar6) {
          iVar4 = iVar6 * iVar17;
          puVar1 = (undefined8 *)(puVar11 + (ulong)(iVar6 - 1) + 1);
          do {
            puVar11[-iVar6] = (undefined8)(puVar11[iVar4]);
            puVar13[-iVar6] = (undefined8)(puVar13[iVar4]);
            puVar11[iVar4 + iVar6] = (undefined8)(*puVar11);
            puVar11 = (undefined8 *)(puVar11 + 1);
            puVar13[iVar4 + iVar6] = (undefined8)(*puVar13);
            puVar13 = (undefined8 *)(puVar13 + 1);
          } while (puVar11 != puVar1);
        }
        lVar23 = lVar23 + 0x60;
        lVar15 = lVar15 + 8;
      } while (lVar23 != lVar14);
    }
  }
  else {
    iVar17 = *(int *)(param_1 + 0x1ac) + 1;
    iVar16 = *(int *)(param_1 + 0x1ac) + 2;
  }
  *(undefined4 *)(lVar22 + 0x60) = 0;
  *(int *)(lVar22 + 100) = iVar17;
  *(int *)(lVar22 + 0x80) = iVar16;
  *(uint *)(lVar22 + 0x78) = *(uint *)(lVar22 + 0x78) ^ 1;
  *(undefined4 *)(lVar22 + 0x7c) = 2;
  return;
}


static lift_fn_register lift_reg_FUN_009a2e60(0x8a2e60UL, (void *)static_cast<void (*)(long, undefined8, uint *, uint)>(&FUN_009a2e60));
