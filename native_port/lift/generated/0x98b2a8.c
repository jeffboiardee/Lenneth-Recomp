#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098b2a8 @ 0x98b2a8

void FUN_0098b2a8(long param_1,long *param_2,uint param_3,undefined8 *param_4) LIFT_C_LABEL("FUN_0098b2a8");
void FUN_0098b2a8(long param_1,long *param_2,uint param_3,undefined8 *param_4)

{
  byte *pbVar1;
  byte *pbVar2;
  int iVar3;
  int iVar4;
  byte bVar5;
  long lVar6;
  int iVar7;
  uint uVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  long lVar11;
  byte *pbVar12;
  long lVar13;
  byte *pbVar14;
  byte *pbVar15;
  byte *pbVar16;
  long lVar17;
  long lVar18;
  long lVar19;
  undefined1 *puVar20;
  undefined1 *puVar21;
  byte *pbVar22;
  byte *pbVar23;
  
  uVar8 = *(uint *)(param_1 + 0x88);
  lVar13 = *(long *)(param_1 + 0x280);
  lVar19 = *(long *)(lVar13 + 0x20);
  lVar6 = *(long *)(param_1 + 0x1b8);
  lVar17 = *(long *)(lVar13 + 0x28);
  lVar18 = *(long *)(lVar13 + 0x30);
  lVar13 = *(long *)(lVar13 + 0x38);
  pbVar23 = (byte *)(*(byte **)(*param_2 + (ulong)(param_3 * 2) * 8));
  pbVar22 = (byte *)(*(byte **)(*param_2 + (ulong)(param_3 * 2 + 1) * 8));
  pbVar15 = (byte *)(*(byte **)(param_2[1] + (ulong)param_3 * 8));
  pbVar16 = (byte *)(*(byte **)(param_2[2] + (ulong)param_3 * 8));
  puVar21 = (undefined1 *)*param_4;
  puVar20 = (undefined1 *)param_4[1];
  if (uVar8 >> 1 != 0) {
    lVar11 = 0;
    puVar9 = (undefined1 *)(puVar21);
    puVar10 = (undefined1 *)(puVar20);
    pbVar12 = (byte *)(pbVar23);
    pbVar14 = (byte *)(pbVar22);
    do {
      pbVar1 = (byte *)(pbVar16 + lVar11);
      pbVar2 = (byte *)(pbVar15 + lVar11);
      bVar5 = *pbVar12;
      lVar11 = lVar11 + 1;
      iVar3 = *(int *)(lVar19 + (ulong)*pbVar1 * 4);
      iVar4 = *(int *)(lVar17 + (ulong)*pbVar2 * 4);
      iVar7 = (int)((ulong)(*(long *)(lVar13 + (ulong)*pbVar2 * 8) +
                           *(long *)(lVar18 + (ulong)*pbVar1 * 8)) >> 0x10);
      *puVar9 = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar3));
      puVar9[1] = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar7));
      puVar9[2] = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar4));
      bVar5 = pbVar12[1];
      puVar9[3] = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar3));
      puVar9[4] = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar7));
      puVar9[5] = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar4));
      bVar5 = *pbVar14;
      *puVar10 = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar3));
      puVar10[1] = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar7));
      puVar10[2] = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar4));
      bVar5 = pbVar14[1];
      puVar10[3] = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar3));
      puVar10[4] = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar7));
      puVar10[5] = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar4));
      puVar9 = (undefined1 *)(puVar9 + 6);
      puVar10 = (undefined1 *)(puVar10 + 6);
      pbVar12 = (byte *)(pbVar12 + 2);
      pbVar14 = (byte *)(pbVar14 + 2);
    } while (lVar11 != (ulong)((uVar8 >> 1) - 1) + 1);
    uVar8 = *(uint *)(param_1 + 0x88);
    pbVar15 = (byte *)(pbVar15 + lVar11);
    pbVar16 = (byte *)(pbVar16 + lVar11);
    pbVar23 = (byte *)(pbVar23 + lVar11 * 2);
    puVar21 = (undefined1 *)(puVar21 + lVar11 * 6);
    pbVar22 = (byte *)(pbVar22 + lVar11 * 2);
    puVar20 = (undefined1 *)(puVar20 + lVar11 * 6);
  }
  if ((uVar8 & 1) != 0) {
    bVar5 = *pbVar23;
    iVar3 = *(int *)(lVar19 + (ulong)*pbVar16 * 4);
    iVar4 = *(int *)(lVar17 + (ulong)*pbVar15 * 4);
    iVar7 = (int)((ulong)(*(long *)(lVar13 + (ulong)*pbVar15 * 8) +
                         *(long *)(lVar18 + (ulong)*pbVar16 * 8)) >> 0x10);
    *puVar21 = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar3));
    puVar21[1] = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar7));
    puVar21[2] = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar4));
    bVar5 = *pbVar22;
    *puVar20 = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar3));
    puVar20[1] = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar7));
    puVar20[2] = *(undefined1 *)(lVar6 + (int)((uint)bVar5 + iVar4));
  }
  return;
}


static lift_fn_register lift_reg_FUN_0098b2a8(0x88b2a8UL, (void *)static_cast<void (*)(long, long *, uint, undefined8 *)>(&FUN_0098b2a8));
