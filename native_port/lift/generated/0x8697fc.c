#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_008697fc @ 0x8697fc

void FUN_008697fc(long *param_1,int *param_2,ulong param_3,ulong param_4,ulong param_5,int param_6) LIFT_C_LABEL("FUN_008697fc");
void FUN_008697fc(long *param_1,int *param_2,ulong param_3,ulong param_4,ulong param_5,int param_6)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  ushort uVar4;
  ushort uVar5;
  long lVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  ushort *puVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  uint local_48 [4];
  uint uStack_38;
  uint local_34;
  uint local_30;
  uint uStack_2c;
  uint local_28 [4];
  long local_18;
  
  uVar8 = (uint)(param_5 >> 0x20);
  uVar11 = (uint)param_5;
  lVar6 = tpidr_el0;
  local_18 = *(long *)(lVar6 + 0x28);
  puVar10 = (ushort *)*param_1;
  uVar9 = 0;
  if ((param_4 & 1) == 0) {
    uVar9 = 0xff000000;
  }
  uVar5 = *puVar10;
  *param_1 = (long)(puVar10 + 1);
  uVar4 = puVar10[1];
  *param_1 = (long)(puVar10 + 2);
  uVar16 = ((uint)(byte)(uVar5 >> 8) | (uint)uVar5 << 0x13) & 0xf800f8;
  uVar12 = ((uint)(uVar4 >> 8) | (uint)uVar4 << 0x13) & 0xf800f8;
  uVar14 = (uVar5 & 0x7e0) >> 1 & 0x300 | (uVar5 >> 5 & 0x3f) << 10;
  uVar17 = (uVar4 & 0x7e0) >> 1 & 0x300 | (uVar4 >> 5 & 0x3f) << 10;
  local_28[0] = uVar16 | uVar9 | uVar14;
  local_28[1] = uVar12 | uVar9 | uVar17;
  if (((uint)uVar4 < (uint)uVar5) || ((param_4 & 1) != 0)) {
    uVar7 = (uVar17 + uVar14 * 2) * 0x15 >> 6;
    uVar18 = (uVar12 + uVar16 * 2) * 0x15 >> 6 & 0xff00ff;
    local_28[3] = (uVar16 + uVar12 * 2) * 0x15 >> 6 & 0xff00ff | uVar9 |
                  (uVar14 + uVar17 * 2) * 0x15 >> 6 & 0xff00;
  }
  else {
    local_28[3] = 0;
    uVar18 = uVar12 + uVar16 >> 1;
    uVar7 = uVar17 + uVar14 >> 1;
  }
  local_28[2] = uVar18 + uVar9 + (uVar7 & 0xff00);
  uVar9 = *(uint *)(puVar10 + 2);
  *param_1 = (long)(puVar10 + 4);
  if (param_6 == 5) {
    local_48[0] = uVar11 & 0xff;
    local_48[1] = uVar11 >> 8 & 0xff;
    if (local_48[0] < local_48[1]) {
      local_30 = 0;
      uVar14 = (local_48[0] + local_48[1] * 4) / 5;
      uVar11 = (local_48[1] * 2 + local_48[0] * 3) / 5;
      uVar16 = (local_48[1] * 3 + local_48[0] * 2) / 5;
      uStack_2c = 0xff;
      local_48[2] = (local_48[1] + local_48[0] * 4) / 5;
    }
    else {
      uVar17 = local_48[1] + local_48[0] * 6;
      uVar11 = local_48[1] * 2 + local_48[0] * 5;
      uVar18 = local_48[0] + local_48[1] * 6;
      uVar16 = local_48[1] * 3 + local_48[0] * 4;
      uVar12 = local_48[1] * 5 + local_48[0] * 2;
      uVar14 = local_48[1] * 4 + local_48[0] * 3;
      uVar19 = uVar17 / 7;
      uVar20 = uVar18 / 7;
      uVar21 = uVar11 / 7;
      uVar7 = uVar16 / 7;
      uVar13 = uVar14 / 7;
      uVar15 = uVar12 / 7;
      local_48[2] = uVar19 + (uVar17 - uVar19 >> 1) >> 2;
      uVar11 = uVar21 + (uVar11 - uVar21 >> 1) >> 2;
      uVar16 = uVar7 + (uVar16 - uVar7 >> 1) >> 2;
      uVar14 = uVar13 + (uVar14 - uVar13 >> 1) >> 2;
      local_30 = uVar15 + (uVar12 - uVar15 >> 1) >> 2;
      uStack_2c = uVar20 + (uVar18 - uVar20 >> 1) >> 2;
    }
    local_48[3] = uVar11 & 0xffff;
    uStack_38 = uVar16 & 0xffff;
    local_34 = uVar14 & 0xffff;
    param_3 = param_3 & 0xffffffff;
    piVar1 = (int *)(param_2 + param_3);
    *param_2 = local_28[(ulong)uVar9 & 3] +
               *(int *)((long)local_48 + ((param_5 & 0x50000) >> 0xe)) * 0x1000000;
    param_2[1] = local_28[(ulong)(uVar9 >> 2) & 3] +
                 *(int *)((long)local_48 + ((param_5 & 0x280000) >> 0x11)) * 0x1000000;
    param_2[2] = local_28[(ulong)(uVar9 >> 4) & 3] +
                 *(int *)((long)local_48 + ((param_5 & 0x1400000) >> 0x14)) * 0x1000000;
    param_2[3] = local_28[(ulong)(uVar9 >> 6) & 3] +
                 *(int *)((long)local_48 + ((param_5 & 0xa000000) >> 0x17)) * 0x1000000;
    *piVar1 = local_28[(ulong)(uVar9 >> 8) & 3] +
              *(int *)((long)local_48 + ((param_5 & 0x50000000) >> 0x1a)) * 0x1000000;
    piVar1[1] = local_28[(ulong)(uVar9 >> 10) & 3] +
                *(int *)((long)local_48 + (param_5 >> 0x1d & 0x14)) * 0x1000000;
    piVar1[2] = local_28[(ulong)(uVar9 >> 0xc) & 3] +
                *(int *)((long)local_48 + ((ulong)uVar8 & 0x14)) * 0x1000000;
    piVar1[3] = local_28[(ulong)(uVar9 >> 0xe) & 3] +
                *(int *)((long)local_48 + ((ulong)(uVar8 >> 3) & 0x14)) * 0x1000000;
    piVar1 = (int *)(piVar1 + param_3);
    piVar2 = (int *)(piVar1 + param_3);
    *piVar1 = local_28[uVar9 >> 0x10 & 3] +
              *(int *)((long)local_48 + ((ulong)(uVar8 >> 6) & 0x14)) * 0x1000000;
    piVar1[1] = local_28[uVar9 >> 0x12 & 3] +
                *(int *)((long)local_48 + ((ulong)(uVar8 >> 9) & 0x14)) * 0x1000000;
    piVar1[2] = local_28[uVar9 >> 0x14 & 3] +
                *(int *)((long)local_48 + ((ulong)(uVar8 >> 0xc) & 0x14)) * 0x1000000;
    piVar1[3] = local_28[uVar9 >> 0x16 & 3] +
                *(int *)((long)local_48 + ((ulong)(uVar8 >> 0xf) & 0x14)) * 0x1000000;
    *piVar2 = local_28[uVar9 >> 0x18 & 3] +
              *(int *)((long)local_48 + ((ulong)(uVar8 >> 0x12) & 0x14)) * 0x1000000;
    piVar2[1] = local_28[uVar9 >> 0x1a & 3] +
                *(int *)((long)local_48 + ((ulong)(uVar8 >> 0x15) & 0x14)) * 0x1000000;
    iVar3 = *(int *)((long)local_48 + ((ulong)(uVar8 >> 0x1b) & 0x14));
    uVar11 = local_28[uVar9 >> 0x1e];
    piVar2[2] = local_28[uVar9 >> 0x1c & 3] +
                *(int *)((long)local_48 + ((ulong)(uVar8 >> 0x18) & 0x14)) * 0x1000000;
    piVar2[3] = uVar11 + iVar3 * 0x1000000;
  }
  else {
    *param_2 = local_28[(ulong)uVar9 & 3] + (uVar11 << 0x1c | (uVar11 & 0xf) << 0x18);
    uVar7 = (uint)(param_5 >> 4);
    param_2[1] = local_28[(ulong)(uVar9 >> 2) & 3] + ((uVar11 & 0xf0) << 0x14 | uVar7 << 0x1c);
    param_3 = param_3 & 0xffffffff;
    uVar17 = (uint)(param_5 >> 8);
    param_2[2] = local_28[(ulong)(uVar9 >> 4) & 3] + ((uVar11 & 0xf00) << 0x10 | uVar17 << 0x1c);
    uVar18 = (uint)(param_5 >> 0xc);
    param_2[3] = local_28[(ulong)(uVar9 >> 6) & 3] + ((uVar11 & 0xf000) << 0xc | uVar18 << 0x1c);
    uVar14 = (uint)(param_5 >> 0x10);
    param_2 = param_2 + param_3;
    *param_2 = local_28[(ulong)(uVar9 >> 8) & 3] + ((uVar11 & 0xf0000) << 8 | uVar14 << 0x1c);
    uVar12 = (uint)(param_5 >> 0x14);
    param_2[1] = local_28[(ulong)(uVar9 >> 10) & 3] + ((uVar11 & 0xf00000) << 4 | uVar12 << 0x1c);
    uVar16 = (uint)(param_5 >> 0x18);
    param_2[2] = local_28[(ulong)(uVar9 >> 0xc) & 3] + (uVar11 & 0xf000000 | uVar16 << 0x1c);
    param_2[3] = local_28[(ulong)(uVar9 >> 0xe) & 3] + (uVar7 & 0xf000000 | uVar11 & 0xf0000000);
    param_2 = param_2 + param_3;
    *param_2 = local_28[uVar9 >> 0x10 & 3] + (uVar17 & 0xf000000 | uVar8 << 0x1c);
    param_2[1] = local_28[uVar9 >> 0x12 & 3] + (uVar18 & 0xf000000 | (uVar8 >> 4) << 0x1c);
    param_2[2] = local_28[uVar9 >> 0x14 & 3] + (uVar14 & 0xf000000 | (uVar8 >> 8) << 0x1c);
    param_2[3] = local_28[uVar9 >> 0x16 & 3] + (uVar12 & 0xf000000 | (uVar8 >> 0xc) << 0x1c);
    param_2 = param_2 + param_3;
    *param_2 = local_28[uVar9 >> 0x18 & 3] + (uVar16 & 0xf000000 | (uVar8 >> 0x10) << 0x1c);
    param_2[1] = local_28[uVar9 >> 0x1a & 3] +
                 ((uint)(param_5 >> 0x1c) & 0xf000000 | (uVar8 >> 0x14) << 0x1c);
    param_2[2] = local_28[uVar9 >> 0x1c & 3] + (uVar8 & 0xf000000 | (uVar8 >> 0x18) << 0x1c);
    param_2[3] = local_28[uVar9 >> 0x1e] + ((uVar8 >> 0x1c) << 0x1c | (uVar8 >> 0x1c) << 0x18);
  }
  if (*(long *)(lVar6 + 0x28) != local_18) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_FUN_008697fc(0x7697fcUL, (void *)static_cast<void (*)(long *, int *, ulong, ulong, ulong, int)>(&FUN_008697fc));
