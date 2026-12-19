#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099dc20 @ 0x99dc20

void FUN_0099dc20(long param_1,long *param_2,uint param_3,undefined8 *param_4,int param_5) LIFT_C_LABEL("FUN_0099dc20");
void FUN_0099dc20(long param_1,long *param_2,uint param_3,undefined8 *param_4,int param_5)

{
  uint uVar1;
  uint uVar2;
  undefined1 uVar3;
  uint uVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined8 *puVar7;
  uint uVar8;
  long lVar9;
  undefined8 *puVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined1 uStack_29;
  undefined1 uStack_21;
  undefined1 uStack_20;
  undefined1 uStack_1f;
  undefined1 uStack_1e;
  undefined1 uStack_1d;
  undefined1 uStack_1c;
  undefined1 uStack_1b;
  undefined1 uStack_1a;
  undefined1 uStack_18;
  undefined1 uStack_17;
  undefined1 uStack_16;
  undefined1 uStack_15;
  undefined1 uStack_14;
  undefined1 uStack_13;
  undefined1 uStack_12;
  
  uVar2 = *(uint *)(param_1 + 0x88);
  uVar1 = (uVar2 - 0x10 >> 4) + 1;
  uVar4 = uVar1 * 0x10;
joined_r0x0099dc50:
  while( true ) {
    do {
      param_5 = param_5 + -1;
      if (param_5 < 0) {
        return;
      }
      uVar8 = param_3 + 1;
      puVar10 = (undefined8 *)(param_4 + 1);
      puVar6 = (undefined1 *)*param_4;
      puVar7 = (undefined8 *)(*(undefined8 **)(*param_2 + (ulong)param_3 * 8));
      param_4 = puVar10;
      param_3 = uVar8;
    } while (uVar2 == 0);
    if (((undefined1 *)((long)puVar7 + (ulong)uVar2) <= (void *)puVar6 ||
         puVar6 + (ulong)uVar2 * 3 <= (void *)puVar7) && (0xf < uVar2)) break;
    lVar9 = 0;
    do {
      uVar3 = *(undefined1 *)((long)puVar7 + lVar9);
      lVar9 = lVar9 + 1;
      puVar6[2] = uVar3;
      puVar6[1] = uVar3;
      *puVar6 = uVar3;
      puVar6 = (undefined1 *)(puVar6 + 3);
    } while ((uint)lVar9 < uVar2);
  }
  if (0xe < uVar2 - 1) goto code_r0x0099dc98;
  uVar8 = 0;
  goto LAB_0099dce0;
code_r0x0099dc98:
  uVar8 = 0;
  puVar5 = (undefined1 *)(puVar6);
  puVar10 = (undefined8 *)(puVar7);
  do {
    uVar12 = puVar10[1];
    uVar11 = *puVar10;
    uVar8 = uVar8 + 1;
    uStack_29 = (undefined1)((ulong)uVar11 >> 0x38);
    uStack_21 = (undefined1)((ulong)uVar12 >> 0x38);
    uStack_20 = (undefined1)uVar11;
    uStack_1f = (undefined1)((ulong)uVar11 >> 8);
    uStack_1e = (undefined1)((ulong)uVar11 >> 0x10);
    uStack_1d = (undefined1)((ulong)uVar11 >> 0x18);
    uStack_1c = (undefined1)((ulong)uVar11 >> 0x20);
    uStack_1b = (undefined1)((ulong)uVar11 >> 0x28);
    uStack_1a = (undefined1)((ulong)uVar11 >> 0x30);
    uStack_18 = (undefined1)uVar12;
    uStack_17 = (undefined1)((ulong)uVar12 >> 8);
    uStack_16 = (undefined1)((ulong)uVar12 >> 0x10);
    uStack_15 = (undefined1)((ulong)uVar12 >> 0x18);
    uStack_14 = (undefined1)((ulong)uVar12 >> 0x20);
    uStack_13 = (undefined1)((ulong)uVar12 >> 0x28);
    uStack_12 = (undefined1)((ulong)uVar12 >> 0x30);
    *puVar5 = uStack_20;
    puVar5[1] = uStack_20;
    puVar5[2] = uStack_20;
    puVar5[3] = uStack_1f;
    puVar5[4] = uStack_1f;
    puVar5[5] = uStack_1f;
    puVar5[6] = uStack_1e;
    puVar5[7] = uStack_1e;
    puVar5[8] = uStack_1e;
    puVar5[9] = uStack_1d;
    puVar5[10] = uStack_1d;
    puVar5[0xb] = uStack_1d;
    puVar5[0xc] = uStack_1c;
    puVar5[0xd] = uStack_1c;
    puVar5[0xe] = uStack_1c;
    puVar5[0xf] = uStack_1b;
    puVar5[0x10] = uStack_1b;
    puVar5[0x11] = uStack_1b;
    puVar5[0x12] = uStack_1a;
    puVar5[0x13] = uStack_1a;
    puVar5[0x14] = uStack_1a;
    puVar5[0x15] = uStack_29;
    puVar5[0x16] = uStack_29;
    puVar5[0x17] = uStack_29;
    puVar5[0x18] = uStack_18;
    puVar5[0x19] = uStack_18;
    puVar5[0x1a] = uStack_18;
    puVar5[0x1b] = uStack_17;
    puVar5[0x1c] = uStack_17;
    puVar5[0x1d] = uStack_17;
    puVar5[0x1e] = uStack_16;
    puVar5[0x1f] = uStack_16;
    puVar5[0x20] = uStack_16;
    puVar5[0x21] = uStack_15;
    puVar5[0x22] = uStack_15;
    puVar5[0x23] = uStack_15;
    puVar5[0x24] = uStack_14;
    puVar5[0x25] = uStack_14;
    puVar5[0x26] = uStack_14;
    puVar5[0x27] = uStack_13;
    puVar5[0x28] = uStack_13;
    puVar5[0x29] = uStack_13;
    puVar5[0x2a] = uStack_12;
    puVar5[0x2b] = uStack_12;
    puVar5[0x2c] = uStack_12;
    puVar5[0x2d] = uStack_21;
    puVar5[0x2e] = uStack_21;
    puVar5[0x2f] = uStack_21;
    puVar5 = (undefined1 *)(puVar5 + 0x30);
    puVar10 = (undefined8 *)(puVar10 + 2);
  } while (uVar8 < uVar1);
  puVar6 = (undefined1 *)(puVar6 + (ulong)uVar4 * 3);
  if (uVar2 != uVar4) {
    uVar8 = uVar4;
LAB_0099dce0:
    uVar3 = *(undefined1 *)((long)puVar7 + (ulong)uVar8);
    puVar6[2] = uVar3;
    puVar6[1] = uVar3;
    *puVar6 = uVar3;
    if (uVar8 + 1 < uVar2) {
      uVar3 = *(undefined1 *)((long)puVar7 + (ulong)(uVar8 + 1));
      puVar6[5] = uVar3;
      puVar6[4] = uVar3;
      puVar6[3] = uVar3;
      if (uVar8 + 2 < uVar2) {
        uVar3 = *(undefined1 *)((long)puVar7 + (ulong)(uVar8 + 2));
        puVar6[8] = uVar3;
        puVar6[7] = uVar3;
        puVar6[6] = uVar3;
        if (uVar8 + 3 < uVar2) {
          uVar3 = *(undefined1 *)((long)puVar7 + (ulong)(uVar8 + 3));
          puVar6[0xb] = uVar3;
          puVar6[10] = uVar3;
          puVar6[9] = uVar3;
          if (uVar8 + 4 < uVar2) {
            uVar3 = *(undefined1 *)((long)puVar7 + (ulong)(uVar8 + 4));
            puVar6[0xe] = uVar3;
            puVar6[0xd] = uVar3;
            puVar6[0xc] = uVar3;
            if (uVar8 + 5 < uVar2) {
              uVar3 = *(undefined1 *)((long)puVar7 + (ulong)(uVar8 + 5));
              puVar6[0x11] = uVar3;
              puVar6[0x10] = uVar3;
              puVar6[0xf] = uVar3;
              if (uVar8 + 6 < uVar2) {
                uVar3 = *(undefined1 *)((long)puVar7 + (ulong)(uVar8 + 6));
                puVar6[0x14] = uVar3;
                puVar6[0x13] = uVar3;
                puVar6[0x12] = uVar3;
                if (uVar8 + 7 < uVar2) {
                  uVar3 = *(undefined1 *)((long)puVar7 + (ulong)(uVar8 + 7));
                  puVar6[0x17] = uVar3;
                  puVar6[0x16] = uVar3;
                  puVar6[0x15] = uVar3;
                  if (uVar8 + 8 < uVar2) {
                    uVar3 = *(undefined1 *)((long)puVar7 + (ulong)(uVar8 + 8));
                    puVar6[0x1a] = uVar3;
                    puVar6[0x19] = uVar3;
                    puVar6[0x18] = uVar3;
                    if (uVar8 + 9 < uVar2) {
                      uVar3 = *(undefined1 *)((long)puVar7 + (ulong)(uVar8 + 9));
                      puVar6[0x1d] = uVar3;
                      puVar6[0x1c] = uVar3;
                      puVar6[0x1b] = uVar3;
                      if (uVar8 + 10 < uVar2) {
                        uVar3 = *(undefined1 *)((long)puVar7 + (ulong)(uVar8 + 10));
                        puVar6[0x20] = uVar3;
                        puVar6[0x1f] = uVar3;
                        puVar6[0x1e] = uVar3;
                        if (uVar8 + 0xb < uVar2) {
                          uVar3 = *(undefined1 *)((long)puVar7 + (ulong)(uVar8 + 0xb));
                          puVar6[0x23] = uVar3;
                          puVar6[0x22] = uVar3;
                          puVar6[0x21] = uVar3;
                          if (uVar8 + 0xc < uVar2) {
                            uVar3 = *(undefined1 *)((long)puVar7 + (ulong)(uVar8 + 0xc));
                            puVar6[0x26] = uVar3;
                            puVar6[0x25] = uVar3;
                            puVar6[0x24] = uVar3;
                            if (uVar8 + 0xd < uVar2) {
                              uVar3 = *(undefined1 *)((long)puVar7 + (ulong)(uVar8 + 0xd));
                              puVar6[0x29] = uVar3;
                              puVar6[0x28] = uVar3;
                              puVar6[0x27] = uVar3;
                              if (uVar8 + 0xe < uVar2) {
                                uVar3 = *(undefined1 *)((long)puVar7 + (ulong)(uVar8 + 0xe));
                                puVar6[0x2c] = uVar3;
                                puVar6[0x2b] = uVar3;
                                puVar6[0x2a] = uVar3;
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
  goto joined_r0x0099dc50;
}


static lift_fn_register lift_reg_FUN_0099dc20(0x89dc20UL, (void *)static_cast<void (*)(long, long *, uint, undefined8 *, int)>(&FUN_0099dc20));
