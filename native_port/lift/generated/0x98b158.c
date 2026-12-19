#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098b158 @ 0x98b158

void FUN_0098b158(long param_1,long *param_2,ulong param_3,undefined8 *param_4) LIFT_C_LABEL("FUN_0098b158");
void FUN_0098b158(long param_1,long *param_2,ulong param_3,undefined8 *param_4)

{
  byte *pbVar1;
  byte *pbVar2;
  int iVar3;
  int iVar4;
  byte bVar5;
  int iVar6;
  undefined1 *puVar7;
  long lVar8;
  uint uVar9;
  long lVar10;
  long lVar11;
  byte *pbVar12;
  byte *pbVar13;
  byte *pbVar14;
  long lVar15;
  long lVar16;
  long lVar17;
  undefined1 *puVar18;
  byte *pbVar19;
  
  uVar9 = *(uint *)(param_1 + 0x88);
  lVar11 = *(long *)(param_1 + 0x280);
  puVar18 = (undefined1 *)*param_4;
  lVar17 = *(long *)(lVar11 + 0x20);
  lVar8 = *(long *)(param_1 + 0x1b8);
  lVar15 = *(long *)(lVar11 + 0x28);
  lVar16 = *(long *)(lVar11 + 0x30);
  lVar11 = *(long *)(lVar11 + 0x38);
  pbVar19 = (byte *)(*(byte **)(*param_2 + (param_3 & 0xffffffff) * 8));
  pbVar13 = (byte *)(*(byte **)(param_2[1] + (param_3 & 0xffffffff) * 8));
  pbVar14 = (byte *)(*(byte **)(param_2[2] + (param_3 & 0xffffffff) * 8));
  if (uVar9 >> 1 != 0) {
    lVar10 = 0;
    puVar7 = (undefined1 *)(puVar18);
    pbVar12 = (byte *)(pbVar19);
    do {
      pbVar1 = (byte *)(pbVar14 + lVar10);
      pbVar2 = (byte *)(pbVar13 + lVar10);
      lVar10 = lVar10 + 1;
      bVar5 = *pbVar12;
      iVar3 = *(int *)(lVar17 + (ulong)*pbVar1 * 4);
      iVar4 = *(int *)(lVar15 + (ulong)*pbVar2 * 4);
      iVar6 = (int)((ulong)(*(long *)(lVar11 + (ulong)*pbVar2 * 8) +
                           *(long *)(lVar16 + (ulong)*pbVar1 * 8)) >> 0x10);
      *puVar7 = *(undefined1 *)(lVar8 + (int)((uint)bVar5 + iVar3));
      puVar7[1] = *(undefined1 *)(lVar8 + (int)((uint)bVar5 + iVar6));
      puVar7[2] = *(undefined1 *)(lVar8 + (int)((uint)bVar5 + iVar4));
      bVar5 = pbVar12[1];
      puVar7[3] = *(undefined1 *)(lVar8 + (int)((uint)bVar5 + iVar3));
      puVar7[4] = *(undefined1 *)(lVar8 + (int)((uint)bVar5 + iVar6));
      puVar7[5] = *(undefined1 *)(lVar8 + (int)((uint)bVar5 + iVar4));
      puVar7 = (undefined1 *)(puVar7 + 6);
      pbVar12 = (byte *)(pbVar12 + 2);
    } while (lVar10 != (ulong)((uVar9 >> 1) - 1) + 1);
    puVar18 = (undefined1 *)(puVar18 + lVar10 * 6);
    uVar9 = *(uint *)(param_1 + 0x88);
    pbVar13 = (byte *)(pbVar13 + lVar10);
    pbVar14 = (byte *)(pbVar14 + lVar10);
    pbVar19 = (byte *)(pbVar19 + lVar10 * 2);
  }
  if ((uVar9 & 1) != 0) {
    bVar5 = *pbVar19;
    lVar10 = *(long *)(lVar11 + (ulong)*pbVar13 * 8);
    lVar11 = *(long *)(lVar16 + (ulong)*pbVar14 * 8);
    iVar3 = *(int *)(lVar15 + (ulong)*pbVar13 * 4);
    *puVar18 = *(undefined1 *)(lVar8 + (int)((uint)bVar5 + *(int *)(lVar17 + (ulong)*pbVar14 * 4)));
    puVar18[1] = *(undefined1 *)
                  (lVar8 + (int)((uint)bVar5 + (int)((ulong)(lVar10 + lVar11) >> 0x10)));
    puVar18[2] = *(undefined1 *)(lVar8 + (int)((uint)bVar5 + iVar3));
  }
  return;
}


static lift_fn_register lift_reg_FUN_0098b158(0x88b158UL, (void *)static_cast<void (*)(long, long *, ulong, undefined8 *)>(&FUN_0098b158));
