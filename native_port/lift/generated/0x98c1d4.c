#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098c1d4 @ 0x98c1d4

void FUN_0098c1d4(long param_1,undefined8 param_2,long param_3,long *param_4) LIFT_C_LABEL("FUN_0098c1d4");
void FUN_0098c1d4(long param_1,undefined8 param_2,long param_3,long *param_4)

{
  undefined1 *puVar1;
  int iVar2;
  undefined1 uVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined8 *puVar6;
  undefined1 *puVar7;
  ulong uVar8;
  ulong uVar9;
  ulong uVar10;
  undefined8 *puVar11;
  int iVar12;
  long lVar13;
  long lVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  undefined1 uStack_19;
  undefined1 uStack_11;
  undefined1 uStack_10;
  undefined1 uStack_f;
  undefined1 uStack_e;
  undefined1 uStack_d;
  undefined1 uStack_c;
  undefined1 uStack_b;
  undefined1 uStack_a;
  undefined1 uStack_8;
  undefined1 uStack_7;
  undefined1 uStack_6;
  undefined1 uStack_5;
  undefined1 uStack_4;
  undefined1 uStack_3;
  undefined1 uStack_2;
  
  lVar14 = *param_4;
  lVar13 = 0;
  iVar12 = 0;
  if (0 < *(int *)(param_1 + 0x1a4)) {
    do {
      uVar10 = (ulong)*(uint *)(param_1 + 0x88);
      puVar6 = (undefined8 *)(*(undefined8 **)(param_3 + lVar13));
      puVar5 = (undefined1 *)(*(undefined1 **)(lVar14 + lVar13 * 2));
      puVar1 = (undefined1 *)(puVar5 + uVar10);
      if ((void *)puVar5 < (void *)puVar1) {
        puVar4 = (undefined1 *)(puVar5 + 2);
        uVar9 = (ulong)(puVar1 + (1 - (long)puVar4)) >> 1;
        uVar10 = uVar9 + 1;
        if (((void *)puVar6 < puVar5 + uVar10 * 2 && (void *)puVar5 < (undefined1 *)((long)puVar6 + uVar10)) ||
           (uVar10 < 0x10)) {
          do {
            puVar7 = (undefined1 *)((long)puVar6 + 1);
            uVar3 = *(undefined1 *)puVar6;
            *puVar5 = uVar3;
            puVar4[-1] = uVar3;
            puVar5 = (undefined1 *)(puVar4 + 2);
            if ((void *)puVar1 <= (void *)puVar4) break;
            puVar6 = (undefined8 *)((long)puVar6 + 2);
            uVar3 = *puVar7;
            *puVar4 = uVar3;
            puVar4[1] = uVar3;
            puVar4 = (undefined1 *)(puVar4 + 4);
          } while ((void *)puVar5 < (void *)puVar1);
        }
        else {
          uVar9 = (uVar9 - 0xf >> 4) + 1;
          if ((undefined1 *)0x1d < puVar1 + (1 - (long)puVar4)) {
            uVar8 = 0;
            puVar4 = (undefined1 *)(puVar5);
            puVar11 = (undefined8 *)(puVar6);
            do {
              uVar16 = puVar11[1];
              uVar15 = *puVar11;
              uVar8 = uVar8 + 1;
              uStack_19 = (undefined1)((ulong)uVar15 >> 0x38);
              uStack_11 = (undefined1)((ulong)uVar16 >> 0x38);
              uStack_10 = (undefined1)uVar15;
              uStack_f = (undefined1)((ulong)uVar15 >> 8);
              uStack_e = (undefined1)((ulong)uVar15 >> 0x10);
              uStack_d = (undefined1)((ulong)uVar15 >> 0x18);
              uStack_c = (undefined1)((ulong)uVar15 >> 0x20);
              uStack_b = (undefined1)((ulong)uVar15 >> 0x28);
              uStack_a = (undefined1)((ulong)uVar15 >> 0x30);
              uStack_8 = (undefined1)uVar16;
              uStack_7 = (undefined1)((ulong)uVar16 >> 8);
              uStack_6 = (undefined1)((ulong)uVar16 >> 0x10);
              uStack_5 = (undefined1)((ulong)uVar16 >> 0x18);
              uStack_4 = (undefined1)((ulong)uVar16 >> 0x20);
              uStack_3 = (undefined1)((ulong)uVar16 >> 0x28);
              uStack_2 = (undefined1)((ulong)uVar16 >> 0x30);
              *puVar4 = uStack_10;
              puVar4[1] = uStack_10;
              puVar4[2] = uStack_f;
              puVar4[3] = uStack_f;
              puVar4[4] = uStack_e;
              puVar4[5] = uStack_e;
              puVar4[6] = uStack_d;
              puVar4[7] = uStack_d;
              puVar4[8] = uStack_c;
              puVar4[9] = uStack_c;
              puVar4[10] = uStack_b;
              puVar4[0xb] = uStack_b;
              puVar4[0xc] = uStack_a;
              puVar4[0xd] = uStack_a;
              puVar4[0xe] = uStack_19;
              puVar4[0xf] = uStack_19;
              puVar4[0x10] = uStack_8;
              puVar4[0x11] = uStack_8;
              puVar4[0x12] = uStack_7;
              puVar4[0x13] = uStack_7;
              puVar4[0x14] = uStack_6;
              puVar4[0x15] = uStack_6;
              puVar4[0x16] = uStack_5;
              puVar4[0x17] = uStack_5;
              puVar4[0x18] = uStack_4;
              puVar4[0x19] = uStack_4;
              puVar4[0x1a] = uStack_3;
              puVar4[0x1b] = uStack_3;
              puVar4[0x1c] = uStack_2;
              puVar4[0x1d] = uStack_2;
              puVar4[0x1e] = uStack_11;
              puVar4[0x1f] = uStack_11;
              puVar4 = (undefined1 *)(puVar4 + 0x20);
              puVar11 = (undefined8 *)(puVar11 + 2);
            } while (uVar8 < uVar9);
            puVar6 = (undefined8 *)(puVar6 + uVar9 * 2);
            puVar5 = (undefined1 *)(puVar5 + uVar9 * 0x20);
            if (uVar10 == uVar9 * 0x10) goto LAB_0098c41c;
            puVar4 = (undefined1 *)(puVar5 + 2);
          }
          uVar3 = *(undefined1 *)puVar6;
          *puVar5 = uVar3;
          puVar5[1] = uVar3;
          if ((void *)puVar4 < (void *)puVar1) {
            uVar3 = *(undefined1 *)((long)puVar6 + 1);
            puVar5[2] = uVar3;
            puVar5[3] = uVar3;
            if (puVar5 + 4 < (void *)puVar1) {
              uVar3 = *(undefined1 *)((long)puVar6 + 2);
              puVar5[4] = uVar3;
              puVar5[5] = uVar3;
              if (puVar5 + 6 < (void *)puVar1) {
                uVar3 = *(undefined1 *)((long)puVar6 + 3);
                puVar5[6] = uVar3;
                puVar5[7] = uVar3;
                if (puVar5 + 8 < (void *)puVar1) {
                  uVar3 = *(undefined1 *)((long)puVar6 + 4);
                  puVar5[8] = uVar3;
                  puVar5[9] = uVar3;
                  if (puVar5 + 10 < (void *)puVar1) {
                    uVar3 = *(undefined1 *)((long)puVar6 + 5);
                    puVar5[10] = uVar3;
                    puVar5[0xb] = uVar3;
                    if (puVar5 + 0xc < (void *)puVar1) {
                      uVar3 = *(undefined1 *)((long)puVar6 + 6);
                      puVar5[0xc] = uVar3;
                      puVar5[0xd] = uVar3;
                      if (puVar5 + 0xe < (void *)puVar1) {
                        uVar3 = *(undefined1 *)((long)puVar6 + 7);
                        puVar5[0xe] = uVar3;
                        puVar5[0xf] = uVar3;
                        if (puVar5 + 0x10 < (void *)puVar1) {
                          uVar3 = *(undefined1 *)(puVar6 + 1);
                          puVar5[0x10] = uVar3;
                          puVar5[0x11] = uVar3;
                          if (puVar5 + 0x12 < (void *)puVar1) {
                            uVar3 = *(undefined1 *)((long)puVar6 + 9);
                            puVar5[0x12] = uVar3;
                            puVar5[0x13] = uVar3;
                            if (puVar5 + 0x14 < (void *)puVar1) {
                              uVar3 = *(undefined1 *)((long)puVar6 + 10);
                              puVar5[0x14] = uVar3;
                              puVar5[0x15] = uVar3;
                              if (puVar5 + 0x16 < (void *)puVar1) {
                                uVar3 = *(undefined1 *)((long)puVar6 + 0xb);
                                puVar5[0x16] = uVar3;
                                puVar5[0x17] = uVar3;
                                if (puVar5 + 0x18 < (void *)puVar1) {
                                  uVar3 = *(undefined1 *)((long)puVar6 + 0xc);
                                  puVar5[0x18] = uVar3;
                                  puVar5[0x19] = uVar3;
                                  if (puVar5 + 0x1a < (void *)puVar1) {
                                    uVar3 = *(undefined1 *)((long)puVar6 + 0xd);
                                    puVar5[0x1a] = uVar3;
                                    puVar5[0x1b] = uVar3;
                                    if (puVar5 + 0x1c < (void *)puVar1) {
                                      uVar3 = *(undefined1 *)((long)puVar6 + 0xe);
                                      puVar5[0x1c] = uVar3;
                                      puVar5[0x1d] = uVar3;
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
LAB_0098c41c:
        uVar10 = (ulong)*(uint *)(param_1 + 0x88);
      }
      iVar2 = iVar12 + 2;
      lVar13 = lVar13 + 8;
      jcopy_sample_rows((long)(lVar14),iVar12,(long)(lVar14),iVar12 + 1,1,uVar10);
      iVar12 = iVar2;
    } while (iVar2 < *(int *)(param_1 + 0x1a4));
  }
  return;
}


static lift_fn_register lift_reg_FUN_0098c1d4(0x88c1d4UL, (void *)static_cast<void (*)(long, undefined8, long, long *)>(&FUN_0098c1d4));
