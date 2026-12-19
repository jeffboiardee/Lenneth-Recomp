#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0098c934(long param_1) LIFT_C_LABEL("FUN_0098c934");
// FUN_0098d18c @ 0x98d18c

void FUN_0098d18c(long *param_1) LIFT_C_LABEL("FUN_0098d18c");
void FUN_0098d18c(long *param_1)

{
  int iVar1;
  undefined1 *puVar2;
  int *piVar3;
  undefined8 uVar4;
  int iVar5;
  undefined8 *puVar6;
  ulong uVar7;
  int *piVar8;
  long lVar9;
  byte *pbVar10;
  long lVar11;
  int iVar12;
  int *piVar13;
  
  lVar11 = param_1[0x52];
  iVar12 = (int)param_1[0xe];
  lVar9 = *(long *)(lVar11 + 0x20);
  *(undefined4 *)((long)param_1 + 0x9c) = *(undefined4 *)(lVar11 + 0x28);
  param_1[0x14] = lVar9;
  if (iVar12 == 1) {
    if ((int)param_1[0x12] == 3) {
      puVar2 = (undefined1 *)(lift_code_addr(LAB_0098d07c));
    }
    else {
      puVar2 = (undefined1 *)(lift_code_addr(LAB_0098d924));
    }
    *(undefined1 **)(lVar11 + 8) = puVar2;
    *(undefined4 *)(lVar11 + 0x4c) = 0;
    if (*(int *)(lVar11 + 0x38) == 0) {
      FUN_0098c934((long)(param_1));
    }
    if (*(long *)(lVar11 + 0x50) == 0) {
      iVar12 = (int)param_1[0x12];
      lVar9 = param_1[0x52];
      if (0 < iVar12) {
        piVar13 = (int *)(lVar9 + 0x3c);
        iVar5 = 0;
        puVar6 = (undefined8 *)(lVar9 + 0x50);
        do {
          iVar1 = *piVar13;
          if (iVar5 < 1) {
LAB_0098d340:
            piVar3 = (int *)lift_icall((void *)(param_1[1]), param_1,1,0x400);
            pbVar10 = (byte *)(&DAT_00a6a6f0);
            uVar7 = -(ulong)(iVar1 - 1U >> 0x1f) & 0xfffffe0000000000 | (ulong)(iVar1 - 1U) << 9;
            piVar8 = (int *)(piVar3);
            do {
              lVar11 = (ulong)*pbVar10 * -0x1fe + 0xfe01;
              if (lVar11 < 0) {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(-lVar11 / (long)uVar7);
                }
                iVar12 = -iVar12;
              }
              else {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(lVar11 / (long)uVar7);
                }
              }
              *piVar8 = iVar12;
              lVar11 = (ulong)pbVar10[1] * -0x1fe + 0xfe01;
              if (lVar11 < 0) {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(-lVar11 / (long)uVar7);
                }
                iVar12 = -iVar12;
              }
              else {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(lVar11 / (long)uVar7);
                }
              }
              piVar8[1] = iVar12;
              lVar11 = (ulong)pbVar10[2] * -0x1fe + 0xfe01;
              if (lVar11 < 0) {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(-lVar11 / (long)uVar7);
                }
                iVar12 = -iVar12;
              }
              else {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(lVar11 / (long)uVar7);
                }
              }
              piVar8[2] = iVar12;
              lVar11 = (ulong)pbVar10[3] * -0x1fe + 0xfe01;
              if (lVar11 < 0) {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(-lVar11 / (long)uVar7);
                }
                iVar12 = -iVar12;
              }
              else {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(lVar11 / (long)uVar7);
                }
              }
              piVar8[3] = iVar12;
              lVar11 = (ulong)pbVar10[4] * -0x1fe + 0xfe01;
              if (lVar11 < 0) {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(-lVar11 / (long)uVar7);
                }
                iVar12 = -iVar12;
              }
              else {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(lVar11 / (long)uVar7);
                }
              }
              piVar8[4] = iVar12;
              lVar11 = (ulong)pbVar10[5] * -0x1fe + 0xfe01;
              if (lVar11 < 0) {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(-lVar11 / (long)uVar7);
                }
                iVar12 = -iVar12;
              }
              else {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(lVar11 / (long)uVar7);
                }
              }
              piVar8[5] = iVar12;
              lVar11 = (ulong)pbVar10[6] * -0x1fe + 0xfe01;
              if (lVar11 < 0) {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(-lVar11 / (long)uVar7);
                }
                iVar12 = -iVar12;
              }
              else {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(lVar11 / (long)uVar7);
                }
              }
              piVar8[6] = iVar12;
              lVar11 = (ulong)pbVar10[7] * -0x1fe + 0xfe01;
              if (lVar11 < 0) {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(-lVar11 / (long)uVar7);
                }
                iVar12 = -iVar12;
              }
              else {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(lVar11 / (long)uVar7);
                }
              }
              piVar8[7] = iVar12;
              lVar11 = (ulong)pbVar10[8] * -0x1fe + 0xfe01;
              if (lVar11 < 0) {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(-lVar11 / (long)uVar7);
                }
                iVar12 = -iVar12;
              }
              else {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(lVar11 / (long)uVar7);
                }
              }
              piVar8[8] = iVar12;
              lVar11 = (ulong)pbVar10[9] * -0x1fe + 0xfe01;
              if (lVar11 < 0) {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(-lVar11 / (long)uVar7);
                }
                iVar12 = -iVar12;
              }
              else {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(lVar11 / (long)uVar7);
                }
              }
              piVar8[9] = iVar12;
              lVar11 = (ulong)pbVar10[10] * -0x1fe + 0xfe01;
              if (lVar11 < 0) {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(-lVar11 / (long)uVar7);
                }
                iVar12 = -iVar12;
              }
              else {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(lVar11 / (long)uVar7);
                }
              }
              piVar8[10] = iVar12;
              lVar11 = (ulong)pbVar10[0xb] * -0x1fe + 0xfe01;
              if (lVar11 < 0) {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(-lVar11 / (long)uVar7);
                }
                iVar12 = -iVar12;
              }
              else {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(lVar11 / (long)uVar7);
                }
              }
              piVar8[0xb] = iVar12;
              lVar11 = (ulong)pbVar10[0xc] * -0x1fe + 0xfe01;
              if (lVar11 < 0) {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(-lVar11 / (long)uVar7);
                }
                iVar12 = -iVar12;
              }
              else {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(lVar11 / (long)uVar7);
                }
              }
              piVar8[0xc] = iVar12;
              lVar11 = (ulong)pbVar10[0xd] * -0x1fe + 0xfe01;
              if (lVar11 < 0) {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(-lVar11 / (long)uVar7);
                }
                iVar12 = -iVar12;
              }
              else {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(lVar11 / (long)uVar7);
                }
              }
              piVar8[0xd] = iVar12;
              lVar11 = (ulong)pbVar10[0xe] * -0x1fe + 0xfe01;
              if (lVar11 < 0) {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(-lVar11 / (long)uVar7);
                }
                iVar12 = -iVar12;
              }
              else {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(lVar11 / (long)uVar7);
                }
              }
              piVar8[0xe] = iVar12;
              lVar11 = (ulong)pbVar10[0xf] * -0x1fe + 0xfe01;
              if (lVar11 < 0) {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(-lVar11 / (long)uVar7);
                }
                iVar12 = -iVar12;
              }
              else {
                iVar12 = 0;
                if (uVar7 != 0) {
                  iVar12 = (int)(lVar11 / (long)uVar7);
                }
              }
              piVar8[0xf] = iVar12;
              piVar8 = (int *)(piVar8 + 0x10);
              pbVar10 = (byte *)(pbVar10 + 0x10);
            } while (piVar8 != piVar3 + 0x100);
            iVar12 = (int)param_1[0x12];
          }
          else {
            if (iVar1 == *(int *)(lVar9 + 0x3c)) {
              lVar11 = 0;
            }
            else {
              if (iVar5 == 1) goto LAB_0098d340;
              if (iVar1 == *(int *)(lVar9 + 0x40)) {
                lVar11 = 1;
              }
              else {
                if (iVar5 == 2) goto LAB_0098d340;
                if (iVar1 == *(int *)(lVar9 + 0x44)) {
                  lVar11 = 2;
                }
                else {
                  if ((iVar5 == 3) || (iVar1 != *(int *)(lVar9 + 0x48))) goto LAB_0098d340;
                  lVar11 = 3;
                }
              }
            }
            piVar3 = (int *)(*(int **)(lVar9 + (lVar11 + 10) * 8));
            if (piVar3 == (int *)0x0) goto LAB_0098d340;
          }
          iVar5 = iVar5 + 1;
          *puVar6 = (undefined8)(piVar3);
          piVar13 = (int *)(piVar13 + 1);
          puVar6 = (undefined8 *)(puVar6 + 1);
        } while (iVar5 < iVar12);
      }
    }
  }
  else if (iVar12 == 0) {
    if ((int)param_1[0x12] != 3) {
      *(undefined1 **)(lVar11 + 8) = lift_code_addr(LAB_0098cf70);
      return;
    }
    *(undefined1 **)(lVar11 + 8) = lift_code_addr(LAB_0098cffc);
  }
  else if (iVar12 == 2) {
    *(undefined4 *)(lVar11 + 0x90) = 0;
    *(undefined1 **)(lVar11 + 8) = lift_code_addr(LAB_0098d740);
    if (*(long *)(lVar11 + 0x70) == 0) {
      lVar9 = param_1[0x11];
      if ((int)param_1[0x12] < 1) {
        return;
      }
      iVar12 = 0;
      puVar6 = (undefined8 *)(lVar11 + 0x70);
      do {
        iVar12 = iVar12 + 1;
        uVar4 = lift_icall((void *)(param_1[1] + 8), param_1,1,(ulong)((long)lVar9 + 2) << 1);
        iVar5 = (int)param_1[0x12];
        *puVar6 = (undefined8)(uVar4);
        puVar6 = (undefined8 *)(puVar6 + 1);
      } while (iVar12 < iVar5);
    }
    else {
      iVar5 = (int)param_1[0x12];
    }
    lVar9 = param_1[0x11];
    if (0 < iVar5) {
      iVar12 = 0;
      puVar6 = (undefined8 *)(lVar11 + 0x70);
      do {
        iVar12 = iVar12 + 1;
        memset((void *)*puVar6,0,(ulong)((int)lVar9 + 2) << 1);
        puVar6 = (undefined8 *)(puVar6 + 1);
      } while (iVar12 < (int)param_1[0x12]);
      return;
    }
  }
  else {
    puVar6 = (undefined8 *)*param_1;
    *(undefined4 *)(puVar6 + 5) = 0x31;
    lift_fcall((unsigned long)(*puVar6));
  }
  return;
}


static lift_fn_register lift_reg_FUN_0098d18c(0x88d18cUL, (void *)static_cast<void (*)(long *)>(&FUN_0098d18c));
