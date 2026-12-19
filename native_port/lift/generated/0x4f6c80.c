#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createClutTable @ 0x4f6c80

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* XpPs1VRam_createClutTable() */

extern "C" void XpPs1VRam_createClutTable(void)

{
  uint6 uVar1;
  uint6 uVar2;
  long lVar3;
  float fVar4;
  float fVar6;
  float fVar7;
  lift_vreg auVar5;
  float fVar8;
  ulong uVar9;
  uint uVar11;
  ulong uVar10;
  uint uVar12;
  uint uVar14;
  undefined8 uVar13;
  ulong uVar15;
  int iVar17;
  lift_vreg auVar16;
  int iVar18;
  ulong uVar19;
  int iVar21;
  lift_vreg auVar20;
  uint uVar22;
  lift_vreg auVar23;
  
  lVar3 = 0;
  auVar5 = NEON_fmov_v(0x41f80000,4);
  uVar9 = (decltype(uVar9))lift_load(&DAT_009f1d68, 0, 8);
  uVar10 = (decltype(uVar10))lift_load(&_DAT_009dde20, 0, 8);
  uVar13 = (decltype(uVar13))lift_load(&_UNK_009dde28, 0, 8);
  do {
    uVar11 = (uint)(uVar10 >> 0x20);
    uVar12 = (uint)(ulong)uVar13;
    uVar14 = (uint)((ulong)uVar13 >> 0x20);
    uVar19 = (decltype(uVar19))CONCAT26((short)(uVar14 >> 5),
                      CONCAT24((short)(uVar12 >> 5),
                               CONCAT22((short)(uVar11 >> 5),(short)(uVar10 >> 5)))) &
             0x1f001f001f001f;
    uVar15 = uVar9 & 0x1f001f001f001f;
    LIFT_LANE(auVar20, 2, 2) = 0;
    LIFT_LANE(auVar20, 0, 2) = (ushort)uVar19;
    LIFT_LANE(auVar20, 4, 2) = (short)(uVar19 >> 0x10);
    LIFT_LANE(auVar20, 6, 2) = 0;
    LIFT_LANE(auVar20, 8, 2) = (short)(uVar19 >> 0x20);
    LIFT_LANE(auVar20, 10, 2) = 0;
    LIFT_LANE(auVar20, 12, 2) = (short)(uVar19 >> 0x30);
    LIFT_LANE(auVar20, 14, 2) = 0;
    uVar19 = (decltype(uVar19))CONCAT26((short)(uVar14 >> 10),
                      CONCAT24((short)(uVar12 >> 10),
                               CONCAT22((short)(uVar11 >> 10),(short)((uint)uVar10 >> 10)))) &
             0x1f001f001f001f;
    LIFT_LANE(auVar16, 2, 2) = 0;
    LIFT_LANE(auVar16, 0, 2) = (ushort)uVar15;
    LIFT_LANE(auVar16, 4, 2) = (short)(uVar15 >> 0x10);
    LIFT_LANE(auVar16, 6, 2) = 0;
    LIFT_LANE(auVar16, 8, 2) = (short)(uVar15 >> 0x20);
    LIFT_LANE(auVar16, 10, 2) = 0;
    LIFT_LANE(auVar16, 12, 2) = (short)(uVar15 >> 0x30);
    LIFT_LANE(auVar16, 14, 2) = 0;
    auVar20 = NEON_ucvtf(auVar20,4);
    auVar16 = NEON_ucvtf(auVar16,4);
    LIFT_LANE(auVar23, 2, 2) = 0;
    LIFT_LANE(auVar23, 0, 2) = (ushort)uVar19;
    LIFT_LANE(auVar23, 4, 2) = (short)(uVar19 >> 0x10);
    LIFT_LANE(auVar23, 6, 2) = 0;
    LIFT_LANE(auVar23, 8, 2) = (short)(uVar19 >> 0x20);
    LIFT_LANE(auVar23, 10, 2) = 0;
    LIFT_LANE(auVar23, 12, 2) = (short)(uVar19 >> 0x30);
    LIFT_LANE(auVar23, 14, 2) = 0;
    fVar4 = LIFT_LANE(auVar5, 0, 4);
    fVar6 = LIFT_LANE(auVar5, 4, 4);
    fVar7 = LIFT_LANE(auVar5, 8, 4);
    fVar8 = LIFT_LANE(auVar5, 12, 4);
    auVar23 = NEON_ucvtf(auVar23,4);
    iVar21 = (int)((LIFT_LANE(auVar20, 8, 4) / fVar7) * 255.0 + 0.0);
    iVar17 = (int)((LIFT_LANE(auVar16, 8, 4) / fVar7) * 255.0 + 0.0);
    iVar18 = (int)((LIFT_LANE(auVar16, 12, 4) / fVar8) * 255.0 + 0.0);
    uVar1 = (decltype(uVar1))CONCAT24((short)(int)((LIFT_LANE(auVar20, 4, 4) / fVar6) * 255.0 + 0.0),
                     (int)((LIFT_LANE(auVar20, 0, 4) / fVar4) * 255.0 + 0.0)) & 0xffff0000ffff;
    uVar2 = (decltype(uVar2))CONCAT24((short)(int)((LIFT_LANE(auVar16, 4, 4) / fVar6) * 255.0 + 0.0),
                     (int)((LIFT_LANE(auVar16, 0, 4) / fVar4) * 255.0 + 0.0)) & 0xffff0000ffff;
    uVar22 = (int)((LIFT_LANE(auVar20, 12, 4) / fVar8) * 255.0 + 0.0) & 0xffff;
    *(char *)(lVar3 + 8 + (long)&DAT_00d26550) = (char)iVar17;
    *(byte *)(lVar3 + 9 + (long)&DAT_00d26550) = (byte)iVar21 | (byte)((uint)iVar17 >> 8);
    *(byte *)(lVar3 + 10 + (long)&DAT_00d26550) =
         (byte)((uint)iVar21 >> 8) | (byte)(int)((LIFT_LANE(auVar23, 8, 4) / fVar7) * 255.0 + 0.0);
    *(undefined1 *)(lVar3 + 11 + (long)&DAT_00d26550) = 0xff;
    *(char *)(lVar3 + 12 + (long)&DAT_00d26550) = (char)iVar18;
    *(byte *)(lVar3 + 13 + (long)&DAT_00d26550) = (byte)uVar22 | (byte)((uint)iVar18 >> 8);
    *(byte *)(lVar3 + 14 + (long)&DAT_00d26550) =
         (byte)(uVar22 >> 8) | (byte)(int)((LIFT_LANE(auVar23, 12, 4) / fVar8) * 255.0 + 0.0);
    *(undefined1 *)(lVar3 + 15 + (long)&DAT_00d26550) = 0xff;
    *(char *)((long)&DAT_00d26550 + lVar3) = (char)uVar2;
    *(byte *)((long)&DAT_00d26550 + lVar3 + 1) = (byte)uVar1 | (byte)(uVar2 >> 8);
    *(byte *)((long)&DAT_00d26550 + lVar3 + 2) =
         (byte)(uVar1 >> 8) | (byte)(int)((LIFT_LANE(auVar23, 0, 4) / fVar4) * 255.0 + 0.0);
    *(undefined1 *)((long)&DAT_00d26550 + lVar3 + 3) = 0xff;
    *(char *)(lVar3 + 4 + (long)&DAT_00d26550) = (char)(uVar2 >> 0x20);
    *(byte *)(lVar3 + 5 + (long)&DAT_00d26550) = (byte)(uVar1 >> 0x20) | (byte)(uVar2 >> 0x28);
    *(byte *)(lVar3 + 6 + (long)&DAT_00d26550) =
         (byte)(uVar1 >> 0x28) | (byte)(int)((LIFT_LANE(auVar23, 4, 4) / fVar6) * 255.0 + 0.0);
    *(undefined1 *)(lVar3 + 7 + (long)&DAT_00d26550) = 0xff;
    lVar3 = lVar3 + 0x10;
    uVar10 = (decltype(uVar10))CONCAT44(uVar11 + 4,(uint)uVar10 + 4);
    uVar13 = (decltype(uVar13))CONCAT44(uVar14 + 4,uVar12 + 4);
    uVar9 = (decltype(uVar9))CONCAT26((short)(uVar9 >> 0x30) + 4,
                     CONCAT24((short)(uVar9 >> 0x20) + 4,
                              CONCAT22((short)(uVar9 >> 0x10) + 4,(short)uVar9 + 4)));
  } while (lVar3 != 0x20000);
  *(uint32_t *)&DAT_00d26550 = (uint32_t)(0);
  return;
}


static lift_fn_register lift_reg_XpPs1VRam_createClutTable(0x3f6c80UL, (void *)static_cast<void (*)()>(&XpPs1VRam_createClutTable));
