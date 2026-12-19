#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_009a2db4(long param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4) LIFT_C_LABEL("FUN_009a2db4");
extern "C" void FUN_009a2e60(long param_1,undefined8 param_2,uint *param_3,uint param_4) LIFT_C_LABEL("FUN_009a2e60");
extern "C" void FUN_009a3224(long param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4) LIFT_C_LABEL("FUN_009a3224");
// FUN_009a3258 @ 0x9a3258

void FUN_009a3258(long *param_1,int param_2) LIFT_C_LABEL("FUN_009a3258");
void FUN_009a3258(long *param_1,int param_2)

{
  long lVar1;
  int iVar2;
  int iVar3;
  long lVar4;
  undefined8 *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  long lVar11;
  uint uVar12;
  undefined8 *puVar13;
  undefined8 *puVar14;
  undefined8 *puVar15;
  uint uVar16;
  undefined8 *puVar17;
  uint uVar18;
  undefined8 uVar19;
  long lVar20;
  undefined8 *puVar21;
  long lVar22;
  undefined8 *puVar23;
  long lVar24;
  long lVar25;
  long lVar26;
  long lVar27;
  undefined8 uVar28;
  
  lVar25 = param_1[0x49];
  if (param_2 == 0) {
    if (*(int *)(param_1[0x50] + 0x10) == 0) {
      *(void **)(lVar25 + 8) = lift_code_addr((const void *)FUN_009a2db4);
    }
    else {
      lVar11 = param_1[7];
      *(void **)(lVar25 + 8) = lift_code_addr((const void *)FUN_009a2e60);
      iVar6 = *(int *)((long)param_1 + 0x1ac);
      lVar26 = param_1[0x26];
      if (0 < (int)lVar11) {
        lVar27 = 0;
        lVar11 = lVar26 + ((ulong)((int)lVar11 - 1) + 1) * 0x60;
        do {
          puVar15 = (undefined8 *)(*(undefined8 **)(*(long *)(lVar25 + 0x68) + lVar27));
          puVar14 = (undefined8 *)(*(undefined8 **)(*(long *)(lVar25 + 0x70) + lVar27));
          uVar10 = 0;
          if (iVar6 != 0) {
            uVar10 = (*(int *)(lVar26 + 0xc) * *(int *)(lVar26 + 0x28)) / iVar6;
          }
          puVar13 = (undefined8 *)(*(undefined8 **)(lVar25 + lVar27 + 0x10));
          uVar9 = uVar10 * (iVar6 + 2);
          if (0 < (int)uVar9) {
            if (((uVar9 < 0xb || (void *)puVar13 < puVar15 + 2 && (void *)puVar15 < puVar13 + 2) ||
                 (void *)puVar13 < puVar14 + 2 && (void *)puVar14 < puVar13 + 2) ||
               ((void *)puVar15 < puVar14 + 2 && (void *)puVar14 < puVar15 + 2)) {
              lVar22 = 0;
              do {
                uVar19 = puVar13[lVar22];
                puVar14[lVar22] = (undefined8)(uVar19);
                puVar15[lVar22] = (undefined8)(uVar19);
                lVar22 = lVar22 + 1;
              } while ((int)lVar22 < (int)uVar9);
            }
            else {
              uVar16 = (uint)((ulong)puVar13 >> 3) & 1;
              uVar12 = uVar9;
              if (uVar16 < uVar9) {
                uVar12 = uVar16;
              }
              if (uVar12 != 0) {
                uVar19 = *puVar13;
                *puVar14 = (undefined8)(uVar19);
                *puVar15 = (undefined8)(uVar19);
              }
              uVar16 = ((uVar9 - uVar12) - 2 >> 1) + 1;
              iVar7 = uVar16 * 2;
              uVar18 = 0;
              puVar17 = (undefined8 *)(puVar15 + uVar12);
              puVar21 = (undefined8 *)(puVar14 + uVar12);
              puVar23 = (undefined8 *)(puVar13 + uVar12);
              do {
                uVar28 = puVar23[1];
                uVar19 = *puVar23;
                uVar18 = uVar18 + 1;
                puVar21[1] = (undefined8)(uVar28);
                *puVar21 = (undefined8)(uVar19);
                puVar17[1] = (undefined8)(uVar28);
                *puVar17 = (undefined8)(uVar19);
                puVar17 = (undefined8 *)(puVar17 + 2);
                puVar21 = (undefined8 *)(puVar21 + 2);
                puVar23 = (undefined8 *)(puVar23 + 2);
              } while (uVar18 < uVar16);
              iVar2 = (uint)(uVar12 != 0) + iVar7;
              if (uVar9 - uVar12 != iVar7) {
                uVar19 = puVar13[iVar2];
                puVar14[iVar2] = (undefined8)(uVar19);
                puVar15[iVar2] = (undefined8)(uVar19);
              }
            }
          }
          uVar12 = uVar10 * 2;
          if (0 < (int)uVar12) {
            iVar2 = uVar9 + uVar10 * -4;
            iVar7 = uVar12 + iVar2;
            lVar24 = (long)iVar2;
            lVar22 = lVar24 + 2;
            lVar20 = (long)iVar7;
            puVar17 = (undefined8 *)(puVar13 + lVar24);
            lVar1 = lVar20 + 2;
            puVar21 = (undefined8 *)(puVar14 + lVar24);
            puVar23 = (undefined8 *)(puVar14 + lVar20);
            puVar5 = (undefined8 *)(puVar13 + lVar20);
            if ((((uVar12 < 10 ||
                  ((void *)puVar17 < puVar14 + lVar22 && (void *)puVar21 < puVar13 + lVar22 ||
                  (void *)puVar17 < puVar14 + lVar1 && (void *)puVar23 < puVar13 + lVar22)) ||
                 (void *)puVar21 < puVar13 + lVar1 && (void *)puVar5 < puVar14 + lVar22) ||
                 lVar24 * 8 < lVar1 * 8 && lVar20 * 8 < lVar22 * 8) ||
               ((void *)puVar5 < puVar14 + lVar1 && (void *)puVar23 < puVar13 + lVar1)) {
              lVar22 = 0;
              do {
                puVar21[lVar22] = (undefined8)(puVar5[lVar22]);
                puVar23[lVar22] = (undefined8)(puVar17[lVar22]);
                lVar22 = lVar22 + 1;
              } while ((int)lVar22 < (int)uVar12);
            }
            else {
              uVar16 = (uint)((ulong)puVar5 >> 3) & 1;
              uVar9 = uVar12;
              if (uVar16 < uVar12) {
                uVar9 = uVar16;
              }
              if (uVar9 != 0) {
                puVar14[iVar2] = (undefined8)(puVar13[iVar7]);
                puVar14[iVar7] = (undefined8)(puVar13[iVar2]);
              }
              uVar16 = ((uVar12 - uVar9) - 2 >> 1) + 1;
              lVar22 = 0;
              iVar8 = uVar16 * 2;
              uVar18 = 0;
              do {
                lVar1 = lVar22 + lVar20 * 8 + (ulong)uVar9 * 8;
                lVar4 = lVar22 + lVar24 * 8 + (ulong)uVar9 * 8;
                puVar17 = (undefined8 *)((long)puVar13 + lVar1);
                puVar21 = (undefined8 *)((long)puVar14 + lVar4);
                puVar23 = (undefined8 *)((long)puVar13 + lVar4);
                puVar5 = (undefined8 *)((long)puVar14 + lVar1);
                uVar19 = *puVar17;
                uVar18 = uVar18 + 1;
                lVar22 = lVar22 + 0x10;
                puVar21[1] = (undefined8)(puVar17[1]);
                *puVar21 = (undefined8)(uVar19);
                uVar19 = *puVar23;
                puVar5[1] = (undefined8)(puVar23[1]);
                *puVar5 = (undefined8)(uVar19);
              } while (uVar18 < uVar16);
              iVar3 = (uint)(uVar9 != 0) + iVar8;
              if (uVar12 - uVar9 != iVar8) {
                iVar7 = iVar7 + iVar3;
                iVar2 = iVar2 + iVar3;
                puVar14[iVar2] = (undefined8)(puVar13[iVar7]);
                puVar14[iVar7] = (undefined8)(puVar13[iVar2]);
              }
            }
          }
          if (0 < (int)uVar10) {
            lVar22 = (long)(int)-uVar10;
            puVar14 = (undefined8 *)(puVar15 + lVar22);
            if (((lVar22 + (int)uVar10) * 8 < 1 || puVar15 + 1 <= (void *)puVar14) && (0xd < uVar10)) {
              uVar12 = (uint)((ulong)puVar14 >> 3) & 1;
              uVar9 = uVar10;
              if (uVar12 < uVar10) {
                uVar9 = uVar12;
              }
              if (uVar9 != 0) {
                puVar15[(int)-uVar10] = (undefined8)(*puVar15);
              }
              uVar19 = *puVar15;
              uVar12 = ((uVar10 - uVar9) - 2 >> 1) + 1;
              uVar16 = 0;
              iVar7 = uVar12 * 2;
              puVar14 = (undefined8 *)(puVar15 + (ulong)uVar9 + lVar22);
              do {
                puVar14[1] = (undefined8)(uVar19);
                *puVar14 = (undefined8)(uVar19);
                uVar16 = uVar16 + 1;
                puVar14 = (undefined8 *)(puVar14 + 2);
              } while (uVar16 < uVar12);
              if (iVar7 != uVar10 - uVar9) {
                puVar15[(int)(((uint)(uVar9 != 0) + iVar7) - uVar10)] = (undefined8)(*puVar15);
              }
            }
            else {
              lVar22 = 0;
              do {
                puVar14[lVar22] = (undefined8)(*puVar15);
                lVar22 = lVar22 + 1;
              } while ((int)lVar22 < (int)uVar10);
            }
          }
          lVar26 = lVar26 + 0x60;
          lVar27 = lVar27 + 8;
        } while (lVar26 != lVar11);
      }
      *(undefined4 *)(lVar25 + 0x78) = 0;
      *(undefined4 *)(lVar25 + 0x7c) = 0;
      *(undefined4 *)(lVar25 + 0x84) = 0;
    }
    *(undefined4 *)(lVar25 + 0x60) = 0;
    *(undefined4 *)(lVar25 + 100) = 0;
    return;
  }
  if (param_2 == 2) {
    *(void **)(lVar25 + 8) = lift_code_addr((const void *)FUN_009a3224);
    return;
  }
  puVar14 = (undefined8 *)*param_1;
  *(undefined4 *)(puVar14 + 5) = 3;
  lift_fcall((unsigned long)(*puVar14));
  return;
}


static lift_fn_register lift_reg_FUN_009a3258(0x8a3258UL, (void *)static_cast<void (*)(long *, int)>(&FUN_009a3258));
