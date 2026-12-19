#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099d81c @ 0x99d81c

void FUN_0099d81c(long param_1,long *param_2,uint param_3,undefined8 *param_4,int param_5) LIFT_C_LABEL("FUN_0099d81c");
void FUN_0099d81c(long param_1,long *param_2,uint param_3,undefined8 *param_4,int param_5)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  undefined8 *puVar4;
  uint uVar5;
  uint uVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined8 *puVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  long lVar13;
  uint uVar14;
  ulong uVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  undefined8 uVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  undefined1 uStack_29;
  undefined1 uStack_21;
  undefined1 uStack_20;
  undefined1 uStack_1f;
  undefined1 uStack_1e;
  undefined1 uStack_1d;
  undefined1 uStack_1c;
  undefined1 uStack_1b;
  undefined1 uStack_1a;
  undefined1 uStack_19;
  undefined1 uStack_18;
  undefined1 uStack_17;
  undefined1 uStack_16;
  undefined1 uStack_15;
  undefined1 uStack_14;
  undefined1 uStack_13;
  undefined1 uStack_12;
  undefined1 uStack_11;
  undefined1 uStack_10;
  undefined1 uStack_f;
  undefined1 uStack_e;
  undefined1 uStack_d;
  undefined1 uStack_c;
  undefined1 uStack_b;
  undefined1 uStack_a;
  undefined1 uStack_9;
  undefined1 uStack_8;
  undefined1 uStack_7;
  undefined1 uStack_6;
  undefined1 uStack_5;
  undefined1 uStack_4;
  undefined1 uStack_3;
  undefined1 uStack_2;
  undefined1 uStack_1;
  
  uVar5 = *(uint *)(param_1 + 0x88);
  uVar15 = (ulong)uVar5;
  uVar1 = (uVar5 - 0x10 >> 4) + 1;
  uVar6 = uVar1 * 0x10;
joined_r0x0099d850:
  while( true ) {
    do {
      param_5 = param_5 + -1;
      if (param_5 < 0) {
        return;
      }
      puVar12 = (undefined1 *)(*(undefined1 **)(param_2[2] + (ulong)param_3 * 8));
      puVar10 = (undefined1 *)(*(undefined1 **)(*param_2 + (ulong)param_3 * 8));
      puVar11 = (undefined1 *)(*(undefined1 **)(param_2[1] + (ulong)param_3 * 8));
      param_3 = param_3 + 1;
      puVar9 = (undefined8 *)(param_4 + 1);
      puVar8 = (undefined1 *)*param_4;
      param_4 = puVar9;
    } while (uVar5 == 0);
    puVar7 = (undefined1 *)(puVar8 + uVar15 * 3);
    if ((0xf < uVar5 &&
         ((puVar10 + uVar15 <= (void *)puVar8 || (void *)puVar7 <= (void *)puVar10) &&
         (puVar11 + uVar15 <= (void *)puVar8 || (void *)puVar7 <= (void *)puVar11))) &&
       (puVar12 + uVar15 <= (void *)puVar8 || (void *)puVar7 <= (void *)puVar12)) break;
    lVar13 = 0;
    do {
      *puVar8 = puVar10[lVar13];
      puVar8[1] = puVar11[lVar13];
      puVar7 = (undefined1 *)(puVar12 + lVar13);
      lVar13 = lVar13 + 1;
      puVar8[2] = *puVar7;
      puVar8 = (undefined1 *)(puVar8 + 3);
    } while ((uint)lVar13 < uVar5);
  }
  if (0xe < uVar5 - 1) goto code_r0x0099d8e4;
  uVar14 = 0;
  goto LAB_0099d948;
code_r0x0099d8e4:
  lVar13 = 0;
  uVar14 = 0;
  puVar7 = (undefined1 *)(puVar8);
  do {
    puVar9 = (undefined8 *)(puVar11 + lVar13);
    puVar4 = (undefined8 *)(puVar12 + lVar13);
    uVar14 = uVar14 + 1;
    uVar19 = *(undefined8 *)((long)(puVar10 + lVar13) + 8);
    uVar16 = *(undefined8 *)(puVar10 + lVar13);
    lVar13 = lVar13 + 0x10;
    uVar20 = puVar9[1];
    uVar17 = *puVar9;
    uVar21 = puVar4[1];
    uVar18 = *puVar4;
    uStack_29 = (undefined1)((ulong)uVar16 >> 0x38);
    uStack_21 = (undefined1)((ulong)uVar19 >> 0x38);
    uStack_20 = (undefined1)uVar17;
    uStack_1f = (undefined1)((ulong)uVar17 >> 8);
    uStack_1e = (undefined1)((ulong)uVar17 >> 0x10);
    uStack_1d = (undefined1)((ulong)uVar17 >> 0x18);
    uStack_1c = (undefined1)((ulong)uVar17 >> 0x20);
    uStack_1b = (undefined1)((ulong)uVar17 >> 0x28);
    uStack_1a = (undefined1)((ulong)uVar17 >> 0x30);
    uStack_19 = (undefined1)((ulong)uVar17 >> 0x38);
    uStack_18 = (undefined1)uVar20;
    uStack_17 = (undefined1)((ulong)uVar20 >> 8);
    uStack_16 = (undefined1)((ulong)uVar20 >> 0x10);
    uStack_15 = (undefined1)((ulong)uVar20 >> 0x18);
    uStack_14 = (undefined1)((ulong)uVar20 >> 0x20);
    uStack_13 = (undefined1)((ulong)uVar20 >> 0x28);
    uStack_12 = (undefined1)((ulong)uVar20 >> 0x30);
    uStack_11 = (undefined1)((ulong)uVar20 >> 0x38);
    uStack_10 = (undefined1)uVar18;
    uStack_f = (undefined1)((ulong)uVar18 >> 8);
    uStack_e = (undefined1)((ulong)uVar18 >> 0x10);
    uStack_d = (undefined1)((ulong)uVar18 >> 0x18);
    uStack_c = (undefined1)((ulong)uVar18 >> 0x20);
    uStack_b = (undefined1)((ulong)uVar18 >> 0x28);
    uStack_a = (undefined1)((ulong)uVar18 >> 0x30);
    uStack_9 = (undefined1)((ulong)uVar18 >> 0x38);
    uStack_8 = (undefined1)uVar21;
    uStack_7 = (undefined1)((ulong)uVar21 >> 8);
    uStack_6 = (undefined1)((ulong)uVar21 >> 0x10);
    uStack_5 = (undefined1)((ulong)uVar21 >> 0x18);
    uStack_4 = (undefined1)((ulong)uVar21 >> 0x20);
    uStack_3 = (undefined1)((ulong)uVar21 >> 0x28);
    uStack_2 = (undefined1)((ulong)uVar21 >> 0x30);
    uStack_1 = (undefined1)((ulong)uVar21 >> 0x38);
    *puVar7 = (char)uVar16;
    puVar7[1] = uStack_20;
    puVar7[2] = uStack_10;
    puVar7[3] = (char)((ulong)uVar16 >> 8);
    puVar7[4] = uStack_1f;
    puVar7[5] = uStack_f;
    puVar7[6] = (char)((ulong)uVar16 >> 0x10);
    puVar7[7] = uStack_1e;
    puVar7[8] = uStack_e;
    puVar7[9] = (char)((ulong)uVar16 >> 0x18);
    puVar7[10] = uStack_1d;
    puVar7[0xb] = uStack_d;
    puVar7[0xc] = (char)((ulong)uVar16 >> 0x20);
    puVar7[0xd] = uStack_1c;
    puVar7[0xe] = uStack_c;
    puVar7[0xf] = (char)((ulong)uVar16 >> 0x28);
    puVar7[0x10] = uStack_1b;
    puVar7[0x11] = uStack_b;
    puVar7[0x12] = (char)((ulong)uVar16 >> 0x30);
    puVar7[0x13] = uStack_1a;
    puVar7[0x14] = uStack_a;
    puVar7[0x15] = uStack_29;
    puVar7[0x16] = uStack_19;
    puVar7[0x17] = uStack_9;
    puVar7[0x18] = (char)uVar19;
    puVar7[0x19] = uStack_18;
    puVar7[0x1a] = uStack_8;
    puVar7[0x1b] = (char)((ulong)uVar19 >> 8);
    puVar7[0x1c] = uStack_17;
    puVar7[0x1d] = uStack_7;
    puVar7[0x1e] = (char)((ulong)uVar19 >> 0x10);
    puVar7[0x1f] = uStack_16;
    puVar7[0x20] = uStack_6;
    puVar7[0x21] = (char)((ulong)uVar19 >> 0x18);
    puVar7[0x22] = uStack_15;
    puVar7[0x23] = uStack_5;
    puVar7[0x24] = (char)((ulong)uVar19 >> 0x20);
    puVar7[0x25] = uStack_14;
    puVar7[0x26] = uStack_4;
    puVar7[0x27] = (char)((ulong)uVar19 >> 0x28);
    puVar7[0x28] = uStack_13;
    puVar7[0x29] = uStack_3;
    puVar7[0x2a] = (char)((ulong)uVar19 >> 0x30);
    puVar7[0x2b] = uStack_12;
    puVar7[0x2c] = uStack_2;
    puVar7[0x2d] = uStack_21;
    puVar7[0x2e] = uStack_11;
    puVar7[0x2f] = uStack_1;
    puVar7 = (undefined1 *)(puVar7 + 0x30);
  } while (uVar14 < uVar1);
  puVar8 = (undefined1 *)(puVar8 + (ulong)uVar6 * 3);
  if (uVar5 != uVar6) {
    uVar14 = uVar6;
LAB_0099d948:
    uVar2 = uVar14 + 1;
    *puVar8 = puVar10[uVar14];
    puVar8[1] = puVar11[uVar14];
    puVar8[2] = puVar12[uVar14];
    if (uVar2 < uVar5) {
      uVar3 = uVar14 + 2;
      puVar8[3] = puVar10[uVar2];
      puVar8[4] = puVar11[uVar2];
      puVar8[5] = puVar12[uVar2];
      if (uVar3 < uVar5) {
        uVar2 = uVar14 + 3;
        puVar8[6] = puVar10[uVar3];
        puVar8[7] = puVar11[uVar3];
        puVar8[8] = puVar12[uVar3];
        if (uVar2 < uVar5) {
          uVar3 = uVar14 + 4;
          puVar8[9] = puVar10[uVar2];
          puVar8[10] = puVar11[uVar2];
          puVar8[0xb] = puVar12[uVar2];
          if (uVar3 < uVar5) {
            uVar2 = uVar14 + 5;
            puVar8[0xc] = puVar10[uVar3];
            puVar8[0xd] = puVar11[uVar3];
            puVar8[0xe] = puVar12[uVar3];
            if (uVar2 < uVar5) {
              uVar3 = uVar14 + 6;
              puVar8[0xf] = puVar10[uVar2];
              puVar8[0x10] = puVar11[uVar2];
              puVar8[0x11] = puVar12[uVar2];
              if (uVar3 < uVar5) {
                uVar2 = uVar14 + 7;
                puVar8[0x12] = puVar10[uVar3];
                puVar8[0x13] = puVar11[uVar3];
                puVar8[0x14] = puVar12[uVar3];
                if (uVar2 < uVar5) {
                  uVar3 = uVar14 + 8;
                  puVar8[0x15] = puVar10[uVar2];
                  puVar8[0x16] = puVar11[uVar2];
                  puVar8[0x17] = puVar12[uVar2];
                  if (uVar3 < uVar5) {
                    uVar2 = uVar14 + 9;
                    puVar8[0x18] = puVar10[uVar3];
                    puVar8[0x19] = puVar11[uVar3];
                    puVar8[0x1a] = puVar12[uVar3];
                    if (uVar2 < uVar5) {
                      uVar3 = uVar14 + 10;
                      puVar8[0x1b] = puVar10[uVar2];
                      puVar8[0x1c] = puVar11[uVar2];
                      puVar8[0x1d] = puVar12[uVar2];
                      if (uVar3 < uVar5) {
                        uVar2 = uVar14 + 0xb;
                        puVar8[0x1e] = puVar10[uVar3];
                        puVar8[0x1f] = puVar11[uVar3];
                        puVar8[0x20] = puVar12[uVar3];
                        if (uVar2 < uVar5) {
                          uVar3 = uVar14 + 0xc;
                          puVar8[0x21] = puVar10[uVar2];
                          puVar8[0x22] = puVar11[uVar2];
                          puVar8[0x23] = puVar12[uVar2];
                          if (uVar3 < uVar5) {
                            uVar2 = uVar14 + 0xd;
                            puVar8[0x24] = puVar10[uVar3];
                            puVar8[0x25] = puVar11[uVar3];
                            puVar8[0x26] = puVar12[uVar3];
                            if (uVar2 < uVar5) {
                              uVar14 = uVar14 + 0xe;
                              puVar8[0x27] = puVar10[uVar2];
                              puVar8[0x28] = puVar11[uVar2];
                              puVar8[0x29] = puVar12[uVar2];
                              if (uVar14 < uVar5) {
                                puVar8[0x2a] = puVar10[uVar14];
                                puVar8[0x2b] = puVar11[uVar14];
                                puVar8[0x2c] = puVar12[uVar14];
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  goto joined_r0x0099d850;
}


static lift_fn_register lift_reg_FUN_0099d81c(0x89d81cUL, (void *)static_cast<void (*)(long, long *, uint, undefined8 *, int)>(&FUN_0099d81c));
