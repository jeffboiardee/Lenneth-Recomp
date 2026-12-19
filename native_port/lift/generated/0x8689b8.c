#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0086955c(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3,undefined8 *param_4,
                 int param_5,uint param_6,uint param_7,int *param_8) LIFT_C_LABEL("FUN_0086955c");
// PVRTDecompressPVRTC @ 0x8689b8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* PVRTDecompressPVRTC(void const*, int, int, void*, bool) */

extern "C" int PVRTDecompressPVRTC(void *param_1,int param_2,int param_3,void *param_4,bool param_5)

{
  ulong *puVar1;
  ulong *puVar2;
  uint *puVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  undefined1 uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  long lVar14;
  lift_vreg auVar15;
  lift_vreg auVar16;
  ulong uVar17;
  ulong uVar18;
  ulong uVar19;
  ulong uVar20;
  ulong uVar21;
  ulong uVar22;
  ulong uVar23;
  ulong uVar24;
  bool bVar25;
  int iVar26;
  undefined8 *puVar27;
  undefined8 *puVar28;
  uint *puVar29;
  uint uVar30;
  long lVar31;
  uint uVar32;
  uint uVar33;
  long lVar34;
  int iVar35;
  ulong uVar36;
  uint uVar37;
  ulong uVar38;
  uint uVar39;
  uint uVar40;
  uint uVar41;
  uint uVar42;
  long lVar43;
  uint uVar44;
  ulong uVar45;
  uint uVar46;
  ulong uVar47;
  ulong uVar48;
  ulong uVar49;
  uint *puVar50;
  uint *puVar51;
  ulong uVar52;
  uint uVar53;
  ulong uVar54;
  long lVar55;
  int iVar56;
  undefined8 uVar57;
  undefined1 auVar58 [13];
  lift_vreg auVar59;
  lift_vreg auVar60;
  int iVar61;
  ulong uVar62;
  ulong uVar63;
  int iVar64;
  ulong uVar65;
  undefined1 auVar66 [13];
  lift_vreg auVar67;
  int iVar68;
  int iVar69;
  int iVar70;
  int iVar71;
  int iVar72;
  uint local_5b4;
  int local_590;
  int local_58c;
  int local_588;
  int local_584;
  int local_580;
  int local_57c;
  int local_578;
  int local_574;
  ulong local_570;
  uint local_568 [2];
  ulong local_560;
  undefined8 local_558;
  ulong local_550 [2];
  undefined1 auStack_540 [16];
  undefined1 auStack_530 [16];
  undefined1 auStack_520 [16];
  undefined1 auStack_510 [16];
  undefined1 auStack_500 [16];
  void *local_4f0;
  void *pvStack_4e8;
  void *pvStack_4e0;
  void *pvStack_4d8;
  void *local_4d0 [4];
  uint local_4b0 [4];
  undefined8 local_4a0;
  uint auStack_498 [122];
  ulong local_2b0 [2];
  uint local_2a0 [124];
  long local_b0;
  
  lVar14 = tpidr_el0;
  local_b0 = *(long *)(lVar14 + 0x28);
  uVar32 = 8;
  if (!param_5) {
    uVar32 = 4;
  }
  uVar52 = (ulong)uVar32;
  uVar39 = 0;
  if (uVar32 != 0) {
    uVar39 = param_2 / (int)uVar32;
  }
  if ((int)uVar39 < 3) {
    uVar39 = 2;
  }
  iVar70 = param_3 + 3;
  if (-1 < param_3) {
    iVar70 = param_3;
  }
  uVar6 = 2;
  if (7 < param_3) {
    uVar6 = iVar70 >> 2;
  }
  local_2a0[0x7a] = 0;
  local_2a0[0x7b] = 0;
  local_2a0[0x78] = 0;
  local_2a0[0x79] = 0;
  local_2a0[0x76] = 0;
  local_2a0[0x77] = 0;
  local_2a0[0x74] = 0;
  local_2a0[0x75] = 0;
  local_2a0[0x72] = 0;
  local_2a0[0x73] = 0;
  local_2a0[0x70] = 0;
  local_2a0[0x71] = 0;
  local_2a0[0x6e] = 0;
  local_2a0[0x6f] = 0;
  local_2a0[0x6c] = 0;
  local_2a0[0x6d] = 0;
  local_2a0[0x6a] = 0;
  local_2a0[0x6b] = 0;
  local_2a0[0x68] = 0;
  local_2a0[0x69] = 0;
  local_2a0[0x66] = 0;
  local_2a0[0x67] = 0;
  local_2a0[100] = 0;
  local_2a0[0x65] = 0;
  local_2a0[0x62] = 0;
  local_2a0[99] = 0;
  local_2a0[0x60] = 0;
  local_2a0[0x61] = 0;
  local_2a0[0x5e] = 0;
  local_2a0[0x5f] = 0;
  local_2a0[0x5c] = 0;
  local_2a0[0x5d] = 0;
  local_2a0[0x5a] = 0;
  local_2a0[0x5b] = 0;
  local_2a0[0x58] = 0;
  local_2a0[0x59] = 0;
  local_2a0[0x56] = 0;
  local_2a0[0x57] = 0;
  local_2a0[0x54] = 0;
  local_2a0[0x55] = 0;
  local_2a0[0x52] = 0;
  local_2a0[0x53] = 0;
  local_2a0[0x50] = 0;
  local_2a0[0x51] = 0;
  local_2a0[0x4e] = 0;
  local_2a0[0x4f] = 0;
  local_2a0[0x4c] = 0;
  local_2a0[0x4d] = 0;
  local_2a0[0x4a] = 0;
  local_2a0[0x4b] = 0;
  local_2a0[0x48] = 0;
  local_2a0[0x49] = 0;
  local_2a0[0x46] = 0;
  local_2a0[0x47] = 0;
  local_2a0[0x44] = 0;
  local_2a0[0x45] = 0;
  local_2a0[0x42] = 0;
  local_2a0[0x43] = 0;
  local_2a0[0x40] = 0;
  local_2a0[0x41] = 0;
  local_2a0[0x3e] = 0;
  local_2a0[0x3f] = 0;
  local_2a0[0x3c] = 0;
  local_2a0[0x3d] = 0;
  local_2a0[0x3a] = 0;
  local_2a0[0x3b] = 0;
  local_2a0[0x38] = 0;
  local_2a0[0x39] = 0;
  local_2a0[0x36] = 0;
  local_2a0[0x37] = 0;
  local_2a0[0x34] = 0;
  local_2a0[0x35] = 0;
  local_2a0[0x32] = 0;
  local_2a0[0x33] = 0;
  local_2a0[0x30] = 0;
  local_2a0[0x31] = 0;
  local_2a0[0x2e] = 0;
  local_2a0[0x2f] = 0;
  local_2a0[0x2c] = 0;
  local_2a0[0x2d] = 0;
  local_2a0[0x2a] = 0;
  local_2a0[0x2b] = 0;
  local_2a0[0x28] = 0;
  local_2a0[0x29] = 0;
  local_2a0[0x26] = 0;
  local_2a0[0x27] = 0;
  local_2a0[0x24] = 0;
  local_2a0[0x25] = 0;
  local_2a0[0x22] = 0;
  local_2a0[0x23] = 0;
  local_2a0[0x20] = 0;
  local_2a0[0x21] = 0;
  local_2a0[0x1e] = 0;
  local_2a0[0x1f] = 0;
  local_2a0[0x1c] = 0;
  local_2a0[0x1d] = 0;
  local_2a0[0x1a] = 0;
  local_2a0[0x1b] = 0;
  local_2a0[0x18] = 0;
  local_2a0[0x19] = 0;
  local_2a0[0x16] = 0;
  local_2a0[0x17] = 0;
  local_2a0[0x14] = 0;
  local_2a0[0x15] = 0;
  local_2a0[0x12] = 0;
  local_2a0[0x13] = 0;
  local_2a0[0x10] = 0;
  local_2a0[0x11] = 0;
  local_2a0[0xe] = 0;
  local_2a0[0xf] = 0;
  local_2a0[0xc] = 0;
  local_2a0[0xd] = 0;
  local_2a0[10] = 0;
  local_2a0[0xb] = 0;
  local_2a0[8] = 0;
  local_2a0[9] = 0;
  local_2a0[6] = 0;
  local_2a0[7] = 0;
  local_2a0[4] = 0;
  local_2a0[5] = 0;
  local_2a0[2] = 0;
  local_2a0[3] = 0;
  local_2a0[0] = 0;
  local_2a0[1] = 0;
  auStack_498[0x78] = 0;
  auStack_498[0x79] = 0;
  auStack_498[0x76] = 0;
  auStack_498[0x77] = 0;
  local_2b0[1] = 0;
  local_2b0[0] = 0;
  auStack_498[0x70] = 0;
  auStack_498[0x71] = 0;
  auStack_498[0x6e] = 0;
  auStack_498[0x6f] = 0;
  auStack_498[0x74] = 0;
  auStack_498[0x75] = 0;
  auStack_498[0x72] = 0;
  auStack_498[0x73] = 0;
  auStack_498[0x68] = 0;
  auStack_498[0x69] = 0;
  auStack_498[0x66] = 0;
  auStack_498[0x67] = 0;
  auStack_498[0x6c] = 0;
  auStack_498[0x6d] = 0;
  auStack_498[0x6a] = 0;
  auStack_498[0x6b] = 0;
  auStack_498[0x60] = 0;
  auStack_498[0x61] = 0;
  auStack_498[0x5e] = 0;
  auStack_498[0x5f] = 0;
  auStack_498[100] = 0;
  auStack_498[0x65] = 0;
  auStack_498[0x62] = 0;
  auStack_498[99] = 0;
  auStack_498[0x58] = 0;
  auStack_498[0x59] = 0;
  auStack_498[0x56] = 0;
  auStack_498[0x57] = 0;
  auStack_498[0x5c] = 0;
  auStack_498[0x5d] = 0;
  auStack_498[0x5a] = 0;
  auStack_498[0x5b] = 0;
  auStack_498[0x50] = 0;
  auStack_498[0x51] = 0;
  auStack_498[0x4e] = 0;
  auStack_498[0x4f] = 0;
  auStack_498[0x54] = 0;
  auStack_498[0x55] = 0;
  auStack_498[0x52] = 0;
  auStack_498[0x53] = 0;
  auStack_498[0x48] = 0;
  auStack_498[0x49] = 0;
  auStack_498[0x46] = 0;
  auStack_498[0x47] = 0;
  auStack_498[0x4c] = 0;
  auStack_498[0x4d] = 0;
  auStack_498[0x4a] = 0;
  auStack_498[0x4b] = 0;
  auStack_498[0x40] = 0;
  auStack_498[0x41] = 0;
  auStack_498[0x3e] = 0;
  auStack_498[0x3f] = 0;
  auStack_498[0x44] = 0;
  auStack_498[0x45] = 0;
  auStack_498[0x42] = 0;
  auStack_498[0x43] = 0;
  auStack_498[0x38] = 0;
  auStack_498[0x39] = 0;
  auStack_498[0x36] = 0;
  auStack_498[0x37] = 0;
  auStack_498[0x3c] = 0;
  auStack_498[0x3d] = 0;
  auStack_498[0x3a] = 0;
  auStack_498[0x3b] = 0;
  auStack_498[0x30] = 0;
  auStack_498[0x31] = 0;
  auStack_498[0x2e] = 0;
  auStack_498[0x2f] = 0;
  auStack_498[0x34] = 0;
  auStack_498[0x35] = 0;
  auStack_498[0x32] = 0;
  auStack_498[0x33] = 0;
  auStack_498[0x28] = 0;
  auStack_498[0x29] = 0;
  auStack_498[0x26] = 0;
  auStack_498[0x27] = 0;
  auStack_498[0x2c] = 0;
  auStack_498[0x2d] = 0;
  auStack_498[0x2a] = 0;
  auStack_498[0x2b] = 0;
  auStack_498[0x20] = 0;
  auStack_498[0x21] = 0;
  auStack_498[0x1e] = 0;
  auStack_498[0x1f] = 0;
  auStack_498[0x24] = 0;
  auStack_498[0x25] = 0;
  auStack_498[0x22] = 0;
  auStack_498[0x23] = 0;
  auStack_498[0x18] = 0;
  auStack_498[0x19] = 0;
  auStack_498[0x16] = 0;
  auStack_498[0x17] = 0;
  auStack_498[0x1c] = 0;
  auStack_498[0x1d] = 0;
  auStack_498[0x1a] = 0;
  auStack_498[0x1b] = 0;
  auStack_498[0x10] = 0;
  auStack_498[0x11] = 0;
  auStack_498[0xe] = 0;
  auStack_498[0xf] = 0;
  auStack_498[0x14] = 0;
  auStack_498[0x15] = 0;
  auStack_498[0x12] = 0;
  auStack_498[0x13] = 0;
  auStack_498[8] = 0;
  auStack_498[9] = 0;
  auStack_498[6] = 0;
  auStack_498[7] = 0;
  auStack_498[0xc] = 0;
  auStack_498[0xd] = 0;
  auStack_498[10] = 0;
  auStack_498[0xb] = 0;
  auStack_498[0] = 0;
  auStack_498[1] = 0;
  local_4a0 = 0;
  auStack_498[4] = 0;
  auStack_498[5] = 0;
  auStack_498[2] = 0;
  auStack_498[3] = 0;
  local_4b0[2] = 0;
  local_4b0[3] = 0;
  local_4b0[0] = 0;
  local_4b0[1] = 0;
  pvStack_4e8 = (void *)0x0;
  local_4f0 = (void *)0x0;
  pvStack_4d8 = (void *)0x0;
  pvStack_4e0 = (void *)0x0;
  if (0 < param_3) {
    iVar70 = *(int *)DAT_00a45b30;
    uVar17 = *(ulong *)DAT_00a45b30 >> 0x20;
    iVar71 = *(int *)DAT_00a45b18;
    uVar18 = *(ulong *)DAT_00a45b18 >> 0x20;
    uVar7 = uVar6;
    if (uVar39 <= uVar6) {
      uVar7 = uVar39;
    }
    uVar37 = 7;
    if (!param_5) {
      uVar37 = 3;
    }
    uVar33 = 8;
    if (!param_5) {
      uVar33 = 4;
    }
    iVar56 = *(int *)DAT_00a45b10;
    uVar19 = *(ulong *)DAT_00a45b10 >> 0x20;
    iVar68 = *(int *)_DAT_00a45b40;
    uVar20 = *(ulong *)_DAT_00a45b40 >> 0x20;
    iVar69 = *(int *)_UNK_00a45b48;
    uVar21 = *(ulong *)_UNK_00a45b48 >> 0x20;
    iVar61 = *(int *)DAT_00a45b20;
    uVar22 = *(ulong *)DAT_00a45b20 >> 0x20;
    iVar64 = *(int *)DAT_00a45b28;
    uVar23 = *(ulong *)DAT_00a45b28 >> 0x20;
    LIFT_LANE(auVar59, 0, 8) = CONCAT44(-(int)(*(ulong *)_DAT_00a45b50 >> 0x20),-*(int *)_DAT_00a45b50);
    LIFT_LANE(auVar59, 8, 4) = -*(int *)_UNK_00a45b58;
    LIFT_LANE(auVar59, 12, 4) = -(int)(*(ulong *)_UNK_00a45b58 >> 0x20);
    iVar72 = *(int *)DAT_00a45b08;
    uVar24 = *(ulong *)DAT_00a45b08 >> 0x20;
    local_5b4 = 0;
    do {
      if (0 < param_2) {
        uVar54 = 0;
        uVar4 = local_5b4 - 2 & param_3 - 1U;
        uVar8 = (local_5b4 & 3 | (local_5b4 >> 1 & 1) << 2) ^ 4;
        uVar38 = (ulong)uVar8;
        uVar5 = uVar4 + 3;
        if (-1 < (int)(local_5b4 - 2 & param_3 - 1U)) {
          uVar5 = uVar4;
        }
        uVar5 = (int)uVar5 >> 2;
        uVar4 = uVar5 + 1 & uVar6 - 1;
        do {
          uVar53 = (uint)uVar54;
          uVar11 = 0;
          if (uVar32 != 0) {
            uVar11 = (int)(uVar53 - (uVar32 >> 1) & param_2 - 1U) / (int)uVar32;
          }
          uVar42 = uVar11;
          if (uVar39 <= uVar6) {
            uVar42 = uVar5;
          }
          uVar30 = uVar11 + 1 & uVar39 - 1;
          if (uVar7 < 2) {
            uVar40 = 0;
            uVar41 = 0;
          }
          else {
            uVar41 = 0;
            uVar40 = 0;
            uVar44 = 1;
            uVar46 = 1;
            do {
              uVar10 = 0;
              if ((uVar46 & uVar5) != 0) {
                uVar10 = uVar44;
              }
              uVar12 = uVar46 & uVar11;
              uVar46 = uVar46 << 1;
              uVar13 = 0;
              if (uVar12 != 0) {
                uVar13 = uVar44 << 1;
              }
              uVar44 = uVar44 << 2;
              uVar40 = uVar10 | uVar40 | uVar13;
              uVar41 = uVar41 + 1;
            } while (uVar46 < uVar7);
          }
          uVar46 = uVar30;
          if (uVar39 <= uVar6) {
            uVar46 = uVar5;
          }
          local_4d0[0] = (void *)((long)param_1 +
                                 (ulong)((uVar42 >> (ulong)(uVar41 & 0x1f)) <<
                                         (ulong)((uVar41 & 0xf) << 1) | uVar40) * 8);
          if (uVar7 < 2) {
            uVar41 = 0;
            uVar42 = 0;
          }
          else {
            uVar42 = 0;
            uVar41 = 0;
            uVar44 = 1;
            uVar40 = 1;
            do {
              uVar10 = 0;
              if ((uVar40 & uVar5) != 0) {
                uVar10 = uVar44;
              }
              uVar12 = uVar40 & uVar30;
              uVar40 = uVar40 << 1;
              uVar13 = 0;
              if (uVar12 != 0) {
                uVar13 = uVar44 << 1;
              }
              uVar44 = uVar44 << 2;
              uVar41 = uVar10 | uVar41 | uVar13;
              uVar42 = uVar42 + 1;
            } while (uVar40 < uVar7);
          }
          uVar40 = uVar11;
          if (uVar39 <= uVar6) {
            uVar40 = uVar4;
          }
          local_4d0[1] = (void *)((long)param_1 +
                                 (ulong)((uVar46 >> (ulong)(uVar42 & 0x1f)) <<
                                         (ulong)((uVar42 & 0xf) << 1) | uVar41) * 8);
          if (uVar7 < 2) {
            uVar41 = 0;
            uVar42 = 0;
          }
          else {
            uVar42 = 0;
            uVar41 = 0;
            uVar44 = 1;
            uVar46 = 1;
            do {
              uVar10 = 0;
              if ((uVar46 & uVar4) != 0) {
                uVar10 = uVar44;
              }
              uVar12 = uVar46 & uVar11;
              uVar46 = uVar46 << 1;
              uVar13 = 0;
              if (uVar12 != 0) {
                uVar13 = uVar44 << 1;
              }
              uVar44 = uVar44 << 2;
              uVar41 = uVar10 | uVar41 | uVar13;
              uVar42 = uVar42 + 1;
            } while (uVar46 < uVar7);
          }
          uVar11 = uVar30;
          if (uVar39 <= uVar6) {
            uVar11 = uVar4;
          }
          local_4d0[2] = (void *)((long)param_1 +
                                 (ulong)((uVar40 >> (ulong)(uVar42 & 0x1f)) <<
                                         (ulong)((uVar42 & 0xf) << 1) | uVar41) * 8);
          if (uVar7 < 2) {
            uVar41 = 0;
            uVar42 = 0;
          }
          else {
            uVar42 = 0;
            uVar41 = 0;
            uVar46 = 1;
            uVar40 = 1;
            do {
              uVar44 = 0;
              if ((uVar40 & uVar4) != 0) {
                uVar44 = uVar46;
              }
              uVar13 = uVar40 & uVar30;
              uVar40 = uVar40 << 1;
              uVar10 = 0;
              if (uVar13 != 0) {
                uVar10 = uVar46 << 1;
              }
              uVar46 = uVar46 << 2;
              uVar41 = uVar44 | uVar41 | uVar10;
              uVar42 = uVar42 + 1;
            } while (uVar40 < uVar7);
          }
          local_4d0[3] = (void *)((long)param_1 +
                                 (ulong)((uVar11 >> (ulong)(uVar42 & 0x1f)) <<
                                         (ulong)((uVar42 & 0xf) << 1) | uVar41) * 8);
          iVar26 = memcmp(&local_4f0,local_4d0,0x20);
          if (iVar26 != 0) {
            LIFT_LANE(auVar15, 8, 8) = LIFT_LANE(auVar59, 8, 8);
            LIFT_LANE(auVar15, 0, 8) = LIFT_LANE(auVar59, 0, 8);
            LIFT_LANE(auVar16, 4, 4) = -(int)uVar20;
            LIFT_LANE(auVar16, 0, 4) = -iVar68;
            LIFT_LANE(auVar16, 8, 4) = -iVar69;
            LIFT_LANE(auVar16, 12, 4) = -(int)uVar21;
            lVar34 = 0;
            uVar36 = 0;
            puVar27 = (undefined8 *)(&local_4a0);
            puVar50 = (uint *)(local_2a0);
            do {
              lVar43 = 0;
              uVar45 = 0;
              uVar47 = uVar36 | 1;
              uVar48 = uVar36 | 2;
              uVar49 = uVar36 | 3;
              puVar28 = (undefined8 *)(puVar27);
              puVar51 = (uint *)(puVar50);
              do {
                puVar29 = (uint *)(local_4d0[lVar34 * 2 + lVar43]);
                puVar2 = (ulong *)(&local_558 + lVar43 * 4 + lVar34 * 8 + -3);
                puVar1 = (ulong *)(puVar2 + 1);
                uVar11 = puVar29[1];
                uVar57 = (decltype(uVar57))CONCAT44(uVar11,uVar11);
                if ((uVar11 >> 0xf & 1) == 0) {
                  uVar62 = (decltype(uVar62))NEON_ushl(uVar57,CONCAT44(-(int)uVar19,-iVar56),4);
                  uVar62 = uVar62 & 0x1e0000001e;
                  uVar30 = (uVar11 & 0xe) << 1 | (uVar11 & 0x7fffffff) >> 2 & 3;
                  *puVar2 = (ulong)CONCAT14((byte)(uVar62 >> 0x24) | (byte)(uVar62 >> 0x20),
                                            (uint)(byte)((byte)((uint)uVar62 >> 4) | (byte)uVar62));
                  uVar42 = uVar11 >> 0xb & 0xe;
                  *(uint *)puVar1 = uVar30;
                }
                else {
                  uVar62 = (decltype(uVar62))NEON_ushl(uVar57,CONCAT44(-(int)uVar24,-iVar72),4);
                  uVar30 = uVar11 & 0x1e | uVar11 >> 4 & 1;
                  *puVar2 = uVar62 & 0x1f0000001f;
                  *(uint *)puVar1 = uVar30;
                  uVar42 = 0xf;
                }
                *(uint *)((long)&local_558 + (lVar34 * 0x10 + lVar43 * 8 + -3) * 4) = uVar42;
                if ((int)uVar11 < 0) {
                  uVar62 = (decltype(uVar62))NEON_ushl(uVar57,CONCAT44(-(int)uVar18,-iVar71),4);
                  uVar41 = uVar11 >> 0x10 & 0x1f;
                  uVar62 = uVar62 & 0x1f0000001f;
                  uVar42 = 0xf;
                }
                else {
                  uVar62 = (decltype(uVar62))NEON_ushl(uVar57,CONCAT44(-(int)uVar22,-iVar61),4);
                  uVar62 = uVar62 & 0x1e0000001e;
                  uVar41 = (uVar11 >> 0x10 & 0xf) << 1;
                  uVar62 = (ulong)CONCAT14((byte)(uVar62 >> 0x24) | (byte)(uVar62 >> 0x20),
                                           (uint)(byte)((byte)(uVar62 >> 4) | (byte)uVar62));
                  uVar42 = uVar11 >> 0x1b & 0xe;
                  *(uint *)puVar1 = uVar30 | uVar30 >> 4;
                }
                (&local_558)[lVar43 * 4 + lVar34 * 8 + -1] = uVar62;
                *(uint *)(&local_558 + lVar43 * 4 + lVar34 * 8) = uVar41;
                *(uint *)((long)&local_558 + (lVar34 * 0x10 + lVar43 * 8 + 1) * 4) = uVar42;
                uVar30 = *puVar29;
                uVar42 = uVar11 & 1;
                lVar31 = uVar49 * 0x40;
                lVar55 = uVar36 * 0x40;
                uVar62 = uVar45 * 4;
                uVar46 = uVar11 & 1;
                uVar44 = uVar11 & 1;
                uVar41 = uVar30 >> 6 & 3;
                uVar40 = uVar30 >> 0x1c & 3;
                if (((uVar11 & 1) == 0) || (!param_5)) {
                  if (!param_5) {
                    lVar55 = lVar55 + -0x2b0;
                    *(uint *)((long)local_2b0 + uVar62 + lVar55 + 0x2b0) = uVar30 & 3;
                    puVar29 = (uint *)(local_4b0 + uVar36 * 0x10 + uVar45);
                    puVar29[2] = uVar42;
                    puVar29[3] = uVar42;
                    *puVar29 = uVar46;
                    puVar29[1] = uVar44;
                    uVar65 = (decltype(uVar65))NEON_ushl(CONCAT44(uVar30,uVar30),CONCAT44(-(int)uVar23,-iVar64),4);
                    puVar29 = (uint *)(local_4b0 + uVar47 * 0x10 + uVar45);
                    puVar29[2] = uVar42;
                    puVar29[3] = uVar42;
                    *puVar29 = uVar46;
                    puVar29[1] = uVar44;
                    puVar29 = (uint *)(local_4b0 + uVar48 * 0x10 + uVar45);
                    puVar29[2] = uVar42;
                    puVar29[3] = uVar42;
                    *puVar29 = uVar46;
                    puVar29[1] = uVar44;
                    LIFT_LANE(auVar60, 4, 4) = uVar30;
                    LIFT_LANE(auVar60, 0, 4) = uVar30;
                    LIFT_LANE(auVar60, 8, 4) = uVar30;
                    LIFT_LANE(auVar60, 12, 4) = uVar30;
                    *(ulong *)((long)local_2b0 + (uVar62 | 4) + lVar55 + 0x2b0) =
                         uVar65 & 0x300000003;
                    auVar67 = NEON_ushl(auVar60,auVar16,4);
                    auVar60 = NEON_ushl(auVar60,auVar15,4);
                    uVar63 = (decltype(uVar63))NEON_ushl(CONCAT44(uVar30,uVar30),CONCAT44(-(int)uVar17,-iVar70),4);
                    local_4b0[uVar49 * 0x10 + uVar45] = uVar42;
                    *(uint *)((long)local_4b0 + (uVar62 | 4) + lVar31 + -0x4b0 + 0x4b0) = uVar42;
                    *(uint *)((long)local_4b0 + (uVar62 | 8) + lVar31 + -0x4b0 + 0x4b0) = uVar42;
                    uVar65 = uVar45 | 3;
                    LIFT_LANE(auVar66, 0, 8) =
                         CONCAT35(0,CONCAT14(LIFT_LANE(auVar67, 4, 1),(uint)(LIFT_LANE(auVar67, 0, 1) & 3)) & 0x3ffffffff);
                    LIFT_LANE(auVar66, 8, 1) = LIFT_LANE(auVar67, 8, 1) & 3;
                    lift_vreg_write_part(auVar66, 9, 3, 0);
                    LIFT_LANE(auVar66, 0xc, 1) = LIFT_LANE(auVar67, 0xc, 1) & 3;
                    LIFT_LANE(auVar58, 0, 8) =
                         CONCAT35(0,CONCAT14(LIFT_LANE(auVar60, 4, 1),(uint)(LIFT_LANE(auVar60, 0, 1) & 3)) & 0x3ffffffff);
                    LIFT_LANE(auVar58, 8, 1) = LIFT_LANE(auVar60, 8, 1) & 3;
                    lift_vreg_write_part(auVar58, 9, 3, 0);
                    LIFT_LANE(auVar58, 0xc, 1) = LIFT_LANE(auVar60, 0xc, 1) & 3;
                    *(uint *)((long)local_2b0 + uVar65 * 4 + lVar55 + 0x2b0) = uVar41;
                    puVar1 = (ulong *)((long)local_2b0 + uVar62 + uVar47 * 0x40);
                    puVar1[1] = (ulong)lift_vreg_read_part(auVar66, 8, 5);
                    *puVar1 = LIFT_LANE(auVar66, 0, 8);
                    puVar1 = (ulong *)((long)local_2b0 + uVar62 + uVar48 * 0x40);
                    puVar1[1] = (ulong)lift_vreg_read_part(auVar58, 8, 5);
                    *puVar1 = LIFT_LANE(auVar58, 0, 8);
                    *(ulong *)((long)local_2b0 + uVar62 + lVar31 + -0x2b0 + 0x2b0) =
                         uVar63 & 0x300000003;
                    puVar29 = (uint *)((long)local_2b0 + (uVar62 | 8) + lVar31 + -0x2b0 + 0x2b0);
                    goto LAB_008690ec;
                  }
                  lVar55 = 0;
                  do {
                    puVar29 = (uint *)((long)puVar51 + lVar55);
                    puVar3 = (uint *)((long)puVar28 + lVar55);
                    puVar29[-4] = -(uVar30 & 1) & 3;
                    puVar29[-3] = -(uVar30 >> 1 & 1) & 3;
                    uVar11 = uVar30 >> 4;
                    puVar3[-2] = uVar42;
                    puVar3[-1] = uVar42;
                    puVar3[-4] = uVar46;
                    puVar3[-3] = uVar44;
                    puVar3[2] = uVar42;
                    puVar3[3] = uVar42;
                    *puVar3 = uVar46;
                    puVar3[1] = uVar44;
                    uVar41 = uVar30 >> 5;
                    uVar40 = uVar30 >> 6;
                    puVar29[-2] = -(uVar30 >> 2 & 1) & 3;
                    puVar29[-1] = -(uVar30 >> 3 & 1) & 3;
                    uVar10 = uVar30 >> 7;
                    lVar55 = lVar55 + 0x40;
                    uVar30 = uVar30 >> 8;
                    *puVar29 = -(uVar11 & 1) & 3;
                    puVar29[1] = -(uVar41 & 1) & 3;
                    puVar29[2] = -(uVar40 & 1) & 3;
                    puVar29[3] = -(uVar10 & 1) & 3;
                  } while (lVar55 != 0x100);
                }
                else {
                  *(uint *)((long)local_2b0 + uVar62 + lVar55) = uVar30 & 3;
                  *(uint *)((long)local_2b0 + (uVar62 | 8) + lVar55) = uVar30 >> 2 & 3;
                  lVar55 = uVar47 * 0x40 + -0x2b0;
                  local_2a0[uVar36 * 0x10 + uVar45] = uVar30 >> 4 & 3;
                  local_2a0[uVar36 * 0x10 + uVar45 + 2] = uVar41;
                  *(uint *)((long)local_2b0 + (uVar62 | 4) + lVar55 + 0x2b0) = uVar30 >> 8 & 3;
                  *(uint *)((long)local_2b0 + (uVar62 | 0xc) + lVar55 + 0x2b0) = uVar30 >> 10 & 3;
                  uVar65 = uVar45 + 7;
                  local_2a0[uVar47 * 0x10 + uVar45 + 1] = uVar30 >> 0xc & 3;
                  *(uint *)((long)local_2b0 + uVar65 * 4 + lVar55 + 0x2b0) = uVar30 >> 0xe & 3;
                  lVar55 = uVar48 * 0x40 + -0x2b0;
                  *(uint *)((long)local_2b0 + uVar62 + lVar55 + 0x2b0) = uVar30 >> 0x10 & 3;
                  *(uint *)((long)local_2b0 + (uVar62 | 8) + lVar55 + 0x2b0) = uVar30 >> 0x12 & 3;
                  local_2a0[uVar48 * 0x10 + uVar45] = uVar30 >> 0x14 & 3;
                  local_2a0[uVar48 * 0x10 + uVar45 + 2] = uVar30 >> 0x16 & 3;
                  puVar29 = (uint *)(local_4b0 + uVar36 * 0x10 + uVar45);
                  puVar29[2] = uVar42;
                  puVar29[3] = uVar42;
                  *puVar29 = uVar46;
                  puVar29[1] = uVar44;
                  puVar29 = (uint *)(local_4b0 + uVar36 * 0x10 + uVar45 + 4);
                  puVar29[2] = uVar42;
                  puVar29[3] = uVar42;
                  *puVar29 = uVar46;
                  puVar29[1] = uVar44;
                  puVar29 = (uint *)(local_4b0 + uVar47 * 0x10 + uVar45);
                  puVar29[2] = uVar42;
                  puVar29[3] = uVar42;
                  *puVar29 = uVar46;
                  puVar29[1] = uVar44;
                  puVar29 = (uint *)(local_4b0 + uVar47 * 0x10 + uVar45 + 4);
                  puVar29[2] = uVar42;
                  puVar29[3] = uVar42;
                  *puVar29 = uVar46;
                  puVar29[1] = uVar44;
                  puVar29 = (uint *)(local_4b0 + uVar48 * 0x10 + uVar45);
                  puVar29[2] = uVar42;
                  puVar29[3] = uVar42;
                  *puVar29 = uVar46;
                  puVar29[1] = uVar44;
                  puVar29 = (uint *)(local_4b0 + uVar48 * 0x10 + uVar45 + 4);
                  puVar29[2] = uVar42;
                  puVar29[3] = uVar42;
                  *puVar29 = uVar46;
                  puVar29[1] = uVar44;
                  puVar29 = (uint *)(local_4b0 + uVar49 * 0x10 + uVar45);
                  puVar29[2] = uVar42;
                  puVar29[3] = uVar42;
                  *puVar29 = uVar46;
                  puVar29[1] = uVar44;
                  puVar29 = (uint *)(auStack_498 + uVar49 * 0x10 + uVar45);
                  *(uint *)((long)local_2b0 + (uVar62 | 4) + lVar31 + -0x2b0 + 0x2b0) =
                       uVar30 >> 0x18 & 3;
                  *(uint *)((long)local_2b0 + (uVar62 | 0xc) + lVar31 + -0x2b0 + 0x2b0) =
                       uVar30 >> 0x1a & 3;
                  local_4b0[uVar49 * 0x10 + uVar45 + 4] = uVar42;
                  local_2a0[uVar49 * 0x10 + uVar45 + 1] = uVar40;
                  auStack_498[uVar49 * 0x10 + (uVar45 - 1)] = uVar42;
                  uVar40 = uVar42;
LAB_008690ec:
                  *puVar29 = uVar40;
                  local_4b0[uVar49 * 0x10 + uVar65] = uVar42;
                  *(uint *)((long)local_2b0 + uVar65 * 4 + lVar31) = uVar30 >> 0x1e;
                }
                lVar43 = lVar43 + 1;
                uVar45 = uVar45 + uVar52;
                puVar28 = (undefined8 *)((long)puVar28 + uVar52 * 4);
                puVar51 = (uint *)(puVar51 + uVar52);
              } while (lVar43 != 2);
              lVar34 = lVar34 + 1;
              uVar36 = uVar36 + 4;
              puVar27 = (undefined8 *)(puVar27 + 0x20);
              puVar50 = (uint *)(puVar50 + 0x40);
            } while (lVar34 != 2);
            pvStack_4e8 = local_4d0[1];
            local_4f0 = local_4d0[0];
            pvStack_4d8 = local_4d0[3];
            pvStack_4e0 = local_4d0[2];
          }
          FUN_0086955c((undefined8 *)(&local_570), (undefined8 *)(local_550), (undefined8 *)(auStack_530), (undefined8 *)(auStack_510), (int)(param_5), (uint)(uVar54 & 0xffffffff), (uint)(local_5b4), (int *)(&local_580));
          FUN_0086955c((undefined8 *)(&local_560), (undefined8 *)(auStack_540), (undefined8 *)(auStack_520), (undefined8 *)(auStack_500), (int)(param_5), (uint)(uVar54 & 0xffffffff), (uint)(local_5b4), (int *)(&local_590));
          uVar11 = (uVar33 & uVar53 << 1 | uVar37 & uVar53) ^ uVar33;
          uVar36 = (ulong)uVar11;
          uVar42 = local_4b0[uVar38 * 0x10 + uVar36];
          if (uVar42 == 0) {
            iVar26 = *(int *)(&DAT_00a45b60 +
                             (long)*(int *)((long)local_2b0 + uVar36 * 4 + uVar38 * 0x40) * 4);
LAB_008693f4:
            bVar25 = false;
          }
          else if (param_5) {
            if (((local_5b4 ^ uVar53) & 1) == 0) {
              iVar26 = *(int *)(&DAT_00a45b60 +
                               (long)*(int *)((long)local_2b0 + uVar36 * 4 + uVar38 * 0x40) * 4);
              goto LAB_008693f4;
            }
            if (uVar42 == 2) {
              iVar26 = *(int *)(&DAT_00a45b60 +
                               (long)*(int *)((long)local_2b0 +
                                             (ulong)(uVar11 + 1) * 4 + uVar38 * 0x40) * 4);
              iVar35 = *(int *)(&DAT_00a45b60 +
                               (long)(int)auStack_498[uVar38 * 0x10 + uVar36 + 0x79] * 4);
            }
            else {
              lVar34 = uVar36 * 4;
              bVar25 = false;
              if (uVar42 == 1) {
                iVar26 = *(int *)(&DAT_00a45b60 +
                                 (long)*(int *)((long)local_2b0 +
                                               lVar34 + (long)(int)(uVar8 - 1) * 0x40) * 4) +
                         *(int *)(&DAT_00a45b60 +
                                 (long)*(int *)((long)local_2b0 + lVar34 + (ulong)(uVar8 + 1) * 0x40
                                               ) * 4) +
                         *(int *)(&DAT_00a45b60 +
                                 (long)(int)auStack_498[uVar38 * 0x10 + uVar36 + 0x79] * 4) +
                         *(int *)(&DAT_00a45b60 +
                                 (long)*(int *)((long)local_2b0 +
                                               (ulong)(uVar11 + 1) * 4 + uVar38 * 0x40) * 4);
                iVar35 = iVar26 + 2;
                iVar26 = iVar26 + 5;
                if (-1 < iVar35) {
                  iVar26 = iVar35;
                }
                iVar26 = iVar26 >> 2;
                goto LAB_00868cec;
              }
              iVar35 = *(int *)(&DAT_00a45b60 +
                               (long)*(int *)((long)local_2b0 +
                                             lVar34 + (long)(int)(uVar8 - 1) * 0x40) * 4);
              iVar26 = *(int *)(&DAT_00a45b60 +
                               (long)*(int *)((long)local_2b0 + lVar34 + (ulong)(uVar8 + 1) * 0x40)
                               * 4);
            }
            bVar25 = false;
            iVar35 = iVar35 + iVar26;
            iVar26 = iVar35 + 2;
            if (-1 < iVar35 + 1) {
              iVar26 = iVar35 + 1;
            }
            iVar26 = iVar26 >> 1;
          }
          else {
            lVar34 = (long)*(int *)((long)local_2b0 + uVar36 * 4 + uVar38 * 0x40);
            iVar26 = *(int *)(&DAT_00a45b70 + lVar34 * 4);
            bVar25 = lVar34 == 2;
          }
LAB_00868cec:
          uVar36 = (ulong)((local_5b4 * param_2 + uVar53) * 4);
          *(char *)((long)param_4 + uVar36) =
               (char)((uint)((local_590 - local_580) * iVar26 + local_580 * 8) >> 3);
          *(char *)((long)param_4 + (uVar36 | 1)) =
               (char)((uint)((local_58c - local_57c) * iVar26 + local_57c * 8) >> 3);
          *(char *)((long)param_4 + (uVar36 | 2)) =
               (char)((uint)((local_588 - local_578) * iVar26 + local_578 * 8) >> 3);
          uVar54 = uVar54 + 1;
          uVar9 = (undefined1)((uint)((local_584 - local_574) * iVar26 + local_574 * 8) >> 3);
          if (bVar25) {
            uVar9 = 0;
          }
          *(undefined1 *)((long)param_4 + (uVar36 | 3)) = uVar9;
        } while (uVar54 != (uint)param_2);
      }
      local_5b4 = local_5b4 + 1;
    } while (local_5b4 != param_3);
  }
  iVar70 = param_3 * param_2;
  if (iVar70 < 0) {
    iVar70 = iVar70 + 1;
  }
  if (*(long *)(lVar14 + 0x28) != local_b0) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar70 >> 1;
}


static lift_fn_register lift_reg_PVRTDecompressPVRTC(0x7689b8UL, (void *)static_cast<int (*)(void *, int, int, void *, bool)>(&PVRTDecompressPVRTC));
