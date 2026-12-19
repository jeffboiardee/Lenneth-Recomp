#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0096026c @ 0x96026c

void lift_c_FUN_0096026c(uint *param_1,long param_2) LIFT_C_LABEL("FUN_0096026c");
void lift_c_FUN_0096026c(uint *param_1,long param_2)

{
  char cVar1;
  uint uVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  byte bVar6;
  byte bVar7;
  ulong uVar8;
  undefined1 *puVar9;
  
  bVar6 = *(byte *)((long)param_1 + 0x11);
  uVar2 = *param_1;
  if (bVar6 < 8) {
    return;
  }
  bVar7 = (byte)param_1[4];
  if ((bVar7 >> 1 & 1) != 0) {
    return;
  }
  uVar8 = (ulong)uVar2;
  if (bVar7 == 0) {
    if (bVar6 == 8) {
      puVar9 = (undefined1 *)(param_2 + (uVar8 - 1));
      puVar4 = (undefined1 *)(puVar9 + uVar8 * 2);
      if (uVar2 == 0) goto LAB_00960308;
      puVar5 = (undefined1 *)(puVar4);
      do {
        puVar3 = (undefined1 *)(puVar5 + -3);
        *puVar5 = *puVar9;
        puVar5[-1] = *puVar9;
        puVar5[-2] = *puVar9;
        puVar5 = (undefined1 *)(puVar3);
        puVar9 = (undefined1 *)(puVar9 + -1);
      } while (puVar3 != puVar4 + (ulong)(uVar2 - 1) * -3 + -3);
    }
    else {
      puVar9 = (undefined1 *)(param_2 + (ulong)uVar2 * 2 + -1);
      if (uVar2 == 0) goto LAB_00960308;
      puVar4 = (undefined1 *)(puVar9);
      puVar5 = (undefined1 *)(puVar9 + uVar8 * 4);
      do {
        *puVar5 = *puVar4;
        puVar5[-1] = puVar4[-1];
        puVar5[-2] = *puVar4;
        puVar5[-3] = puVar4[-1];
        puVar3 = (undefined1 *)(puVar4 + -2);
        puVar5[-4] = *puVar4;
        puVar5[-5] = puVar4[-1];
        puVar4 = (undefined1 *)(puVar3);
        puVar5 = (undefined1 *)(puVar5 + -6);
      } while (puVar3 != puVar9 + (ulong)(uVar2 - 1) * -2 + -2);
    }
  }
  else {
    if (bVar7 != 4) goto LAB_00960308;
    if (bVar6 == 8) {
      puVar9 = (undefined1 *)(param_2 + uVar8 * 2 + -1);
      if (uVar2 == 0) goto LAB_00960308;
      puVar4 = (undefined1 *)(puVar9);
      puVar5 = (undefined1 *)(puVar9 + uVar8 * 2);
      do {
        puVar3 = (undefined1 *)(puVar4 + -2);
        *puVar5 = *puVar4;
        puVar5[-1] = puVar4[-1];
        puVar5[-2] = puVar4[-1];
        puVar5[-3] = puVar4[-1];
        puVar4 = (undefined1 *)(puVar3);
        puVar5 = (undefined1 *)(puVar5 + -4);
      } while (puVar3 != puVar9 + (ulong)(uVar2 - 1) * -2 + -2);
    }
    else {
      puVar9 = (undefined1 *)(param_2 + uVar8 * 4 + -1);
      if (uVar2 == 0) goto LAB_00960308;
      puVar4 = (undefined1 *)(puVar9 + uVar8 * 4);
      puVar5 = (undefined1 *)(puVar9);
      do {
        puVar3 = (undefined1 *)(puVar5 + -4);
        *puVar4 = *puVar5;
        puVar4[-1] = puVar5[-1];
        puVar4[-2] = puVar5[-2];
        puVar4[-3] = puVar5[-3];
        puVar4[-4] = puVar5[-2];
        puVar4[-5] = puVar5[-3];
        puVar4[-6] = puVar5[-2];
        puVar4[-7] = puVar5[-3];
        puVar4 = (undefined1 *)(puVar4 + -8);
        puVar5 = (undefined1 *)(puVar3);
      } while (puVar3 != puVar9 + (ulong)(uVar2 - 1) * -4 + -4);
    }
  }
  bVar7 = (byte)param_1[4];
  bVar6 = *(byte *)((long)param_1 + 0x11);
LAB_00960308:
  *(byte *)(param_1 + 4) = bVar7 | 2;
  cVar1 = *(char *)((long)param_1 + 0x12) + '\x02';
  *(char *)((long)param_1 + 0x12) = cVar1;
  bVar6 = bVar6 * cVar1;
  *(byte *)((long)param_1 + 0x13) = bVar6;
  if (bVar6 < 8) {
    *(ulong *)(param_1 + 2) = bVar6 * uVar8 + 7 >> 3;
  }
  else {
    *(ulong *)(param_1 + 2) = (bVar6 >> 3) * uVar8;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_FUN_0096026c_86026c(0x86026cUL, (void *)static_cast<void (*)(uint *, long)>(&lift_c_FUN_0096026c));
