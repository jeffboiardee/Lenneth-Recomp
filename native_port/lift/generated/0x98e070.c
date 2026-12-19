#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0098e070 @ 0x98e070

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0098e070(long param_1) LIFT_C_LABEL("FUN_0098e070");
void FUN_0098e070(long param_1)

{
  ulong uVar1;
  lift_vreg auVar2;
  ulong uVar3;
  long lVar4;
  undefined8 *puVar5;
  int iVar6;
  uint uVar7;
  ulong uVar8;
  uint uVar9;
  int *piVar10;
  int iVar11;
  int *piVar12;
  int iVar13;
  int iVar14;
  long lVar15;
  lift_vreg auVar16;
  int iVar17;
  int iVar18;
  int iVar19;
  int iVar20;
  int iVar21;
  int iVar22;
  int iVar23;
  int iVar24;
  int iVar25;
  int iVar27;
  int iVar28;
  int iVar29;
  lift_vreg auVar26;
  lift_vreg auVar30;
  lift_vreg auVar31;
  
  lVar15 = *(long *)(param_1 + 0x290);
  lVar4 = lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 8)), param_1,1,0x7fc);
  uVar1 = lVar4 + 0x3fc;
  *(ulong *)(lVar15 + 0x50) = uVar1;
  uVar8 = -(uVar1 >> 2 & 3);
  uVar7 = (uint)uVar8 & 3;
  if ((uVar8 & 3) == 0) {
    iVar14 = 4;
    iVar13 = 0x10;
    iVar6 = 0x10;
    uVar8 = 0;
    iVar11 = 0x10;
    uVar9 = 0;
  }
  else {
    *(undefined4 *)(lVar4 + 0x3fc) = 0;
    uVar9 = uVar7;
    if (uVar7 == 1) {
      iVar11 = 0xf;
    }
    else {
      *(undefined4 *)(lVar4 + 0x400) = 1;
      *(undefined4 *)(lVar4 + 0x3f8) = 0xffffffff;
      if (uVar7 == 3) {
        *(undefined4 *)(lVar4 + 0x404) = 2;
        iVar11 = 0xd;
        *(undefined4 *)(lVar4 + 0x3f4) = 0xfffffffe;
      }
      else {
        iVar11 = 0xe;
        uVar9 = 2;
      }
    }
    uVar8 = (ulong)uVar7;
    iVar13 = 0xc;
    iVar6 = 0x10 - uVar7;
    iVar14 = 3;
  }
  LIFT_LANE(auVar16, 8, 8) = lift_load(&_UNK_0098e3b8, 0, 8);
  LIFT_LANE(auVar16, 0, 8) = lift_load(&_DAT_0098e3b0, 0, 8);
  piVar10 = (int *)(lVar4 + (uVar8 + 0xff) * 4);
  iVar25 = uVar9 + *(int *)_DAT_0098e390;
  iVar27 = uVar9 + (int)(*(ulong *)_DAT_0098e390 >> 0x20);
  iVar28 = uVar9 + *(int *)_UNK_0098e398;
  iVar29 = uVar9 + (int)(*(ulong *)_UNK_0098e398 >> 0x20);
  puVar5 = (undefined8 *)(lVar4 + uVar8 * -4 + 0x3f0);
  iVar21 = uVar9 + *(int *)_DAT_0098e3a0;
  iVar22 = uVar9 + (int)(*(ulong *)_DAT_0098e3a0 >> 0x20);
  iVar23 = uVar9 + *(int *)_UNK_0098e3a8;
  iVar24 = uVar9 + (int)(*(ulong *)_UNK_0098e3a8 >> 0x20);
  iVar17 = uVar9 + *(int *)_DAT_0098e3c0;
  iVar18 = uVar9 + (int)(*(ulong *)_DAT_0098e3c0 >> 0x20);
  iVar19 = uVar9 + *(int *)_UNK_0098e3c8;
  iVar20 = uVar9 + (int)(*(ulong *)_UNK_0098e3c8 >> 0x20);
  LIFT_LANE(auVar31, 0, 4) = -iVar25;
  LIFT_LANE(auVar31, 4, 4) = -iVar27;
  LIFT_LANE(auVar31, 8, 4) = -iVar28;
  LIFT_LANE(auVar31, 12, 4) = -iVar29;
  LIFT_LANE(auVar30, 0, 4) = -iVar21;
  LIFT_LANE(auVar30, 4, 4) = -iVar22;
  LIFT_LANE(auVar30, 8, 4) = -iVar23;
  LIFT_LANE(auVar30, 12, 4) = -iVar24;
  piVar10[2] = iVar28;
  piVar10[3] = iVar29;
  *piVar10 = iVar25;
  piVar10[1] = iVar27;
  auVar31 = a64_TBL(ZEXT816(0),auVar31,auVar16);
  auVar30 = a64_TBL(ZEXT816(0),auVar30,auVar16);
  LIFT_LANE(auVar26, 4, 4) = -iVar18;
  LIFT_LANE(auVar26, 0, 4) = -iVar17;
  LIFT_LANE(auVar26, 8, 4) = -iVar19;
  LIFT_LANE(auVar26, 12, 4) = -iVar20;
  auVar26 = a64_TBL(ZEXT816(0),auVar26,auVar16);
  iVar27 = *(int *)_UNK_0098e3d8;
  uVar3 = *(ulong *)_UNK_0098e3d8 >> 0x20;
  iVar25 = *(int *)_DAT_0098e3d0;
  uVar8 = *(ulong *)_DAT_0098e3d0 >> 0x20;
  puVar5[1] = (undefined8)(LIFT_LANE(auVar31, 8, 8));
  *puVar5 = (undefined8)(LIFT_LANE(auVar31, 0, 8));
  *(ulong *)(piVar10 + 6) = CONCAT44(iVar24,iVar23);
  *(ulong *)(piVar10 + 4) = CONCAT44(iVar22,iVar21);
  puVar5[-1] = (undefined8)(LIFT_LANE(auVar30, 8, 8));
  puVar5[-2] = (undefined8)(LIFT_LANE(auVar30, 0, 8));
  *(ulong *)(piVar10 + 10) = CONCAT44(iVar20,iVar19);
  *(ulong *)(piVar10 + 8) = CONCAT44(iVar18,iVar17);
  puVar5[-3] = (undefined8)(LIFT_LANE(auVar26, 8, 8));
  puVar5[-4] = (undefined8)(LIFT_LANE(auVar26, 0, 8));
  iVar25 = uVar9 + iVar25;
  iVar17 = uVar9 + (int)uVar8;
  iVar27 = uVar9 + iVar27;
  iVar18 = uVar9 + (int)uVar3;
  if (iVar14 == 4) {
    *(ulong *)(piVar10 + 0xe) = CONCAT44(iVar18,iVar27);
    *(ulong *)(piVar10 + 0xc) = CONCAT44(iVar17,iVar25);
    LIFT_LANE(auVar2, 4, 4) = -iVar17;
    LIFT_LANE(auVar2, 0, 4) = -iVar25;
    LIFT_LANE(auVar2, 8, 4) = -iVar27;
    LIFT_LANE(auVar2, 12, 4) = -iVar18;
    auVar26 = a64_TBL(ZEXT816(0),auVar2,auVar16);
    puVar5[-5] = (undefined8)(LIFT_LANE(auVar26, 8, 8));
    puVar5[-6] = (undefined8)(LIFT_LANE(auVar26, 0, 8));
  }
  uVar9 = uVar9 + iVar13;
  if (iVar6 != iVar13) {
    *(uint *)(uVar1 + (long)(int)uVar9 * 4) = uVar9;
    *(uint *)(uVar1 + (long)(int)-uVar9 * 4) = -uVar9;
    if (iVar11 - iVar13 != 1) {
      lVar15 = uVar1 + (ulong)uVar9 * 4;
      iVar6 = -(uVar9 + 1);
      *(uint *)(lVar15 + 4) = uVar9 + 1;
      *(int *)(uVar1 + (long)iVar6 * 4) = iVar6;
      if (iVar11 - iVar13 != 2) {
        iVar6 = -(uVar9 + 2);
        *(uint *)(lVar15 + 8) = uVar9 + 2;
        *(int *)(uVar1 + (long)iVar6 * 4) = iVar6;
      }
    }
  }
  iVar6 = 0x10;
  uVar7 = 0x10;
  piVar10 = (int *)(lVar4 + 0x3bc);
  piVar12 = (int *)(lVar4 + 0x43c);
  do {
    *piVar12 = iVar6;
    uVar7 = uVar7 + 1;
    *piVar10 = -iVar6;
    iVar6 = iVar6 + (uVar7 & 1 ^ 1);
    piVar10 = (int *)(piVar10 + -1);
    piVar12 = (int *)(piVar12 + 1);
  } while (uVar7 != 0x30);
  iVar11 = -iVar6;
  uVar8 = -(lVar4 + 0x4bcU >> 2 & 3);
  uVar7 = (uint)uVar8 & 3;
  if ((uVar8 & 3) == 0) {
    uVar8 = 0;
    iVar25 = 0xd0;
    iVar13 = 0xd0;
    uVar9 = 0x34;
    iVar17 = 0xd0;
    iVar14 = 0x30;
  }
  else {
    *(int *)(lVar4 + 0x4bc) = iVar6;
    *(int *)(lVar4 + 0x33c) = iVar11;
    if (uVar7 == 1) {
      iVar25 = 0xcf;
      iVar14 = 0x31;
    }
    else {
      *(int *)(lVar4 + 0x4c0) = iVar6;
      *(int *)(lVar4 + 0x338) = iVar11;
      if (uVar7 == 3) {
        *(int *)(lVar4 + 0x4c4) = iVar6;
        iVar25 = 0xcd;
        *(int *)(lVar4 + 0x334) = iVar11;
        iVar14 = 0x33;
      }
      else {
        iVar25 = 0xce;
        iVar14 = 0x32;
      }
    }
    uVar8 = (ulong)uVar7;
    uVar9 = 0x33;
    iVar13 = 0xd0 - uVar7;
    iVar17 = 0xcc;
  }
  puVar5 = (undefined8 *)(lVar4 + uVar8 * -4 + 0x330);
  uVar7 = 0;
  piVar10 = (int *)(lVar4 + (uVar8 + 0x12f) * 4);
  do {
    piVar10[2] = iVar6;
    piVar10[3] = iVar6;
    *piVar10 = iVar6;
    piVar10[1] = iVar6;
    uVar7 = uVar7 + 1;
    puVar5[1] = (undefined8)(CONCAT44(iVar11,iVar11));
    *puVar5 = (undefined8)(CONCAT44(iVar11,iVar11));
    puVar5 = (undefined8 *)(puVar5 + -2);
    piVar10 = (int *)(piVar10 + 4);
  } while (uVar7 < uVar9);
  uVar7 = iVar14 + iVar17;
  if (iVar17 != iVar13) {
    *(int *)(uVar1 + (long)(int)uVar7 * 4) = iVar6;
    *(int *)(uVar1 + (long)(int)-uVar7 * 4) = iVar11;
    if (iVar25 - iVar17 != 1) {
      lVar4 = uVar1 + (ulong)uVar7 * 4;
      *(int *)(lVar4 + 4) = iVar6;
      *(int *)(uVar1 + (long)(int)-(uVar7 + 1) * 4) = iVar11;
      if (iVar25 - iVar17 != 2) {
        *(int *)(lVar4 + 8) = iVar6;
        *(int *)(uVar1 + (long)(int)-(uVar7 + 2) * 4) = iVar11;
      }
    }
  }
  return;
}


static lift_fn_register lift_reg_FUN_0098e070(0x88e070UL, (void *)static_cast<void (*)(long)>(&FUN_0098e070));
