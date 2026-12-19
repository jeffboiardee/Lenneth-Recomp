#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004e33f0(long param_1,void *param_2);
extern "C" void FUN_004e3690(long param_1,void *param_2);
extern "C" void FUN_004e381c(long param_1,void *param_2);
extern "C" void FUN_004e3aec(long param_1,void *param_2);
extern "C" void FUN_004e3c78(long param_1,void *param_2);
extern "C" void FUN_004e3ef4(long param_1,void *param_2);
extern "C" void FUN_004e4170(long param_1,undefined8 *param_2);
extern "C" void FUN_004e4558(long param_1,undefined8 *param_2);
extern "C" void FUN_004e4b58(long param_1,undefined8 *param_2);
extern "C" void FUN_004e51fc(long param_1);
extern "C" void FUN_004e52d8(undefined8 *param_1);
extern "C" void FUN_004e57a4(long param_1);
extern "C" void FUN_004e5f6c(undefined8 *param_1);
extern "C" void FUN_004e6258(undefined8 param_1,uint param_2);
// FUN_004dbcdc @ 0x4dbcdc

void FUN_004dbcdc(ulong *param_1,undefined8 param_2,undefined8 param_3,void *param_4) LIFT_C_LABEL("FUN_004dbcdc");
void FUN_004dbcdc(ulong *param_1,undefined8 param_2,undefined8 param_3,void *param_4)

{
  ulong uVar1;
  ulong uVar2;
  ushort uVar3;
  uint uVar4;
  long lVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  bool bVar11;
  bool bVar12;
  bool bVar13;
  int iVar14;
  uint *puVar15;
  undefined8 *puVar16;
  undefined8 *puVar17;
  long *plVar18;
  undefined4 *puVar19;
  float *pfVar20;
  int iVar21;
  int iVar22;
  uint uVar23;
  ulong uVar24;
  code *pcVar25;
  ulong uVar26;
  undefined8 uVar27;
  undefined8 uVar28;
  uint uVar29;
  uint uVar30;
  short sVar31;
  float fVar32;
  float fVar33;
  undefined4 uVar34;
  float fVar35;
  undefined4 uVar36;
  lift_vreg auVar37;
  short sVar38;
  short sVar39;
  float fVar40;
  float fVar41;
  undefined4 uVar42;
  float fVar43;
  undefined4 uVar44;
  lift_vreg auVar45;
  short sVar46;
  short sVar47;
  float fVar48;
  undefined4 uVar49;
  undefined4 uVar50;
  lift_vreg auVar51;
  short sVar52;
  short sVar53;
  float fVar54;
  undefined4 uVar55;
  undefined4 uVar56;
  undefined8 uVar57;
  lift_vreg auVar58;
  undefined1 uVar59;
  undefined1 uVar60;
  undefined2 uVar61;
  undefined1 uVar62;
  byte bVar63;
  undefined1 uVar64;
  undefined2 uVar65;
  undefined1 uVar66;
  undefined1 uVar67;
  undefined2 uVar68;
  undefined1 uVar69;
  undefined1 uVar70;
  undefined2 uVar71;
  float fVar72;
  undefined8 uVar73;
  float fVar74;
  float fVar75;
  float fVar76;
  float fVar77;
  float fVar78;
  short sVar79;
  undefined2 local_a0;
  undefined2 local_9e;
  undefined2 local_9c;
  undefined2 local_9a;
  long local_98;
  
  puVar6 = (decltype(puVar6))lift_load(&PTR_g_ScrScale_00bc5fd8, 0, 8);
  puVar10 = (decltype(puVar10))lift_load(&PTR_g_frameBufferInfos_00bc48b8, 0, 8);
  puVar9 = (decltype(puVar9))lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8);
  puVar8 = (decltype(puVar8))lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8);
  lVar5 = tpidr_el0;
  local_98 = *(long *)(lVar5 + 0x28);
  bVar13 = *(short *)((*(unsigned char **)&PTR_g_Env_00bc0128) + 0x22) != 0 || *(short *)((*(unsigned char **)&PTR_g_Env_00bc0128) + 0x20) != 0;
  if (param_1 != (ulong *)0x0) {
    fVar76 = *(float *)lift_load(&PTR_g_ScrScale_00bc5fd8, 0, 8);
    fVar75 = *(float *)((*(unsigned char **)&PTR_g_ScrScale_00bc5fd8) + 8);
    bVar11 = false;
    if ((*(float *)((*(unsigned char **)&PTR_g_ScrScale_00bc5fd8) + 4) == 1.0) && (bVar11 = false, !lift_isnan(fVar76))) {
      bVar11 = fVar76 == 1.0;
    }
    bVar12 = false;
    if ((bVar11) && (bVar12 = false, !lift_isnan(*(float *)((*(unsigned char **)&PTR_g_ScrScale_00bc5fd8) + 0xc)))) {
      bVar12 = *(float *)((*(unsigned char **)&PTR_g_ScrScale_00bc5fd8) + 0xc) == 1.0;
    }
    bVar11 = false;
    if ((bVar12) && (bVar11 = false, !lift_isnan(fVar75))) {
      bVar11 = fVar75 == 1.0;
    }
    bVar63 = bVar13 | 2;
    if (bVar11) {
      bVar63 = bVar13;
    }
    fVar77 = (float)(int)*(short *)((*(unsigned char **)&PTR_g_Env_00bc0128) + 0x20);
    fVar78 = (float)(int)*(short *)((*(unsigned char **)&PTR_g_Env_00bc0128) + 0x22);
    uVar73 = (decltype(uVar73))NEON_fmov(0xbf800000,4);
    fVar72 = lift_f32lo((uint64_t)(uVar73));
    fVar74 = lift_f32hi((uint64_t)(uVar73));
    switch(bVar63) {
    case 0:
      do {
        if ((*param_1 & 3) == 0) goto switchD_004dbe9c_caseD_e6;
        bVar63 = *(byte *)((long)param_1 + 0xb);
        uVar23 = (uint)(char)bVar63;
        uVar29 = uVar23;
        if (-1 < (char)bVar63) {
          uVar29 = (int)(char)bVar63 & 0xfffffffc;
          if (puVar8[0x21] != '\0') {
            uVar23 = uVar23 | 2;
            *(byte *)((long)param_1 + 0xb) = (byte)uVar23;
          }
          puVar8[0x20] = (byte)(uVar23 >> 1) & 1;
          puVar8[0x22] = *(byte *)((long)param_1 + 0xb) & 1;
        }
        puVar6 = (decltype(puVar6))lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8);
        switch(uVar29 & 0xff) {
        case 0x10:
          FUN_004e57a4((long)(param_1));
          break;
        default:
          if ((*param_1 & 3) != 0) goto LAB_004e33b0;
          break;
        case 0x14:
          FUN_004e5f6c((undefined8 *)(param_1));
          break;
        case 0x1c:
          FUN_004e52d8((undefined8 *)(param_1));
          break;
        case 0x20:
          puVar15 = (uint *)xpLibgpu_GetGuMemory(0x24);
          uVar73 = (decltype(uVar73))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0xe),
                                       (int)*(short *)((long)param_1 + 0xc)),4);
          uVar27 = (decltype(uVar27))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x12),(int)(short)param_1[2])
                              ,4);
          uVar28 = (decltype(uVar28))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x16),
                                       (int)*(short *)((long)param_1 + 0x14)),4);
          *(undefined8 *)puVar15 = uVar73;
          *(undefined8 *)(puVar15 + 3) = uVar27;
          *(undefined8 *)(puVar15 + 6) = uVar28;
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          goto LAB_004dd6d4;
        case 0x24:
          puVar19 = (undefined4 *)xpLibgpu_GetGuMemory(0x3c);
          uVar3 = *(ushort *)((long)param_1 + 0x1a);
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = uVar3 >> 5 & 3;
          *(uint *)puVar8 = uVar3 >> 7 & 3;
          *(ushort *)(puVar8 + 6) = (uVar3 & 0xf) << 6;
          uVar29 = uVar3 >> 2 & 0x200 | (uVar3 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar3 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0x14);
          sVar46 = *(short *)((long)param_1 + 0x1c);
          sVar52 = *(short *)((long)param_1 + 0xe);
          sVar39 = *(short *)((long)param_1 + 0x16);
          sVar47 = *(short *)((long)param_1 + 0x1e);
          uVar50 = (decltype(uVar50))NEON_ucvtf((uint)(byte)param_1[2]);
          uVar56 = (decltype(uVar56))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          uVar34 = (decltype(uVar34))NEON_ucvtf((uint)(byte)param_1[3]);
          uVar42 = (decltype(uVar42))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x19));
          uVar36 = (decltype(uVar36))NEON_ucvtf((uint)(byte)param_1[4]);
          uVar44 = (decltype(uVar44))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x21));
          *puVar19 = uVar50;
          puVar19[1] = uVar56;
          puVar19[5] = uVar34;
          puVar19[6] = uVar42;
          uVar73 = (decltype(uVar73))NEON_scvtf(CONCAT44((int)sVar52,(int)sVar31),4);
          uVar27 = (decltype(uVar27))NEON_scvtf(CONCAT44((int)sVar39,(int)sVar38),4);
          uVar28 = (decltype(uVar28))NEON_scvtf(CONCAT44((int)sVar47,(int)sVar46),4);
          puVar19[10] = uVar36;
          puVar19[0xb] = uVar44;
          *(undefined8 *)(puVar19 + 2) = uVar73;
          *(undefined8 *)(puVar19 + 7) = uVar27;
          *(undefined8 *)(puVar19 + 0xc) = uVar28;
          FUN_004e33f0((long)(param_1), (void *)(puVar19));
          break;
        case 0x28:
          puVar15 = (uint *)xpLibgpu_GetGuMemory(0x30);
          uVar73 = (decltype(uVar73))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0xe),
                                       (int)*(short *)((long)param_1 + 0xc)),4);
          uVar27 = (decltype(uVar27))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x12),(int)(short)param_1[2])
                              ,4);
          uVar28 = (decltype(uVar28))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x16),
                                       (int)*(short *)((long)param_1 + 0x14)),4);
          uVar57 = (decltype(uVar57))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x1a),(int)(short)param_1[3])
                              ,4);
          *(undefined8 *)puVar15 = uVar73;
          *(undefined8 *)(puVar15 + 3) = uVar27;
          *(undefined8 *)(puVar15 + 6) = uVar28;
          *(undefined8 *)(puVar15 + 9) = uVar57;
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          iVar14 = 4;
          iVar22 = 4;
          goto LAB_004dd6d8;
        case 0x2c:
          puVar19 = (undefined4 *)xpLibgpu_GetGuMemory(0x50);
          uVar3 = *(ushort *)((long)param_1 + 0x1a);
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = uVar3 >> 5 & 3;
          *(uint *)puVar8 = uVar3 >> 7 & 3;
          *(ushort *)(puVar8 + 6) = (uVar3 & 0xf) << 6;
          uVar29 = uVar3 >> 2 & 0x200 | (uVar3 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar3 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0x14);
          sVar46 = *(short *)((long)param_1 + 0x1c);
          sVar52 = *(short *)((long)param_1 + 0x24);
          sVar39 = *(short *)((long)param_1 + 0xe);
          sVar47 = *(short *)((long)param_1 + 0x16);
          sVar53 = *(short *)((long)param_1 + 0x1e);
          sVar79 = *(short *)((long)param_1 + 0x26);
          uVar34 = (decltype(uVar34))NEON_ucvtf((uint)(byte)param_1[2]);
          uVar42 = (decltype(uVar42))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          uVar49 = (decltype(uVar49))NEON_ucvtf((uint)(byte)param_1[3]);
          uVar55 = (decltype(uVar55))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x19));
          uVar36 = (decltype(uVar36))NEON_ucvtf((uint)(byte)param_1[4]);
          uVar44 = (decltype(uVar44))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x21));
          uVar50 = (decltype(uVar50))NEON_ucvtf((uint)(byte)param_1[5]);
          uVar56 = (decltype(uVar56))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x29));
          *puVar19 = uVar34;
          puVar19[1] = uVar42;
          puVar19[5] = uVar49;
          puVar19[6] = uVar55;
          uVar73 = (decltype(uVar73))NEON_scvtf(CONCAT44((int)sVar39,(int)sVar31),4);
          uVar27 = (decltype(uVar27))NEON_scvtf(CONCAT44((int)sVar47,(int)sVar38),4);
          uVar28 = (decltype(uVar28))NEON_scvtf(CONCAT44((int)sVar53,(int)sVar46),4);
          uVar57 = (decltype(uVar57))NEON_scvtf(CONCAT44((int)sVar79,(int)sVar52),4);
          puVar19[10] = uVar36;
          puVar19[0xb] = uVar44;
          puVar19[0xf] = uVar50;
          puVar19[0x10] = uVar56;
          *(undefined8 *)(puVar19 + 2) = uVar73;
          *(undefined8 *)(puVar19 + 7) = uVar27;
          *(undefined8 *)(puVar19 + 0xc) = uVar28;
          *(undefined8 *)(puVar19 + 0x11) = uVar57;
          FUN_004e381c((long)(param_1), (void *)(puVar19));
          break;
        case 0x30:
          puVar15 = (uint *)xpLibgpu_GetGuMemory(0x30);
          uVar73 = (decltype(uVar73))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0xe),
                                       (int)*(short *)((long)param_1 + 0xc)),4);
          uVar27 = (decltype(uVar27))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x16),
                                       (int)*(short *)((long)param_1 + 0x14)),4);
          uVar28 = (decltype(uVar28))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x1e),
                                       (int)*(short *)((long)param_1 + 0x1c)),4);
          *(undefined8 *)(puVar15 + 1) = uVar73;
          *(undefined8 *)(puVar15 + 5) = uVar27;
          *(undefined8 *)(puVar15 + 9) = uVar28;
          if (puVar8[0x22] == '\0') {
            uVar29 = (uint3)param_1[1] | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          *puVar15 = uVar29;
          if (puVar8[0x22] == '\0') {
            uVar29 = (uint3)param_1[2] | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          puVar15[4] = uVar29;
          if (puVar8[0x22] == '\0') {
            uVar29 = (uint3)param_1[3] | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          puVar15[8] = uVar29;
          uVar61 = *(undefined2 *)(puVar8 + 0x24);
          bVar63 = 0xff;
          goto LAB_004dd6c4;
        case 0x34:
          puVar19 = (undefined4 *)xpLibgpu_GetGuMemory(0x54);
          uVar3 = *(ushort *)((long)param_1 + 0x1e);
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = uVar3 >> 5 & 3;
          *(uint *)puVar8 = uVar3 >> 7 & 3;
          *(ushort *)(puVar8 + 6) = (uVar3 & 0xf) << 6;
          uVar29 = uVar3 >> 2 & 0x200 | (uVar3 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar3 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          sVar31 = *(short *)((long)param_1 + 0xc);
          uVar24 = param_1[3];
          sVar38 = *(short *)((long)param_1 + 0x24);
          sVar46 = *(short *)((long)param_1 + 0xe);
          sVar52 = *(short *)((long)param_1 + 0x1a);
          sVar39 = *(short *)((long)param_1 + 0x26);
          uVar50 = (decltype(uVar50))NEON_ucvtf((uint)(byte)param_1[2]);
          uVar56 = (decltype(uVar56))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          uVar34 = (decltype(uVar34))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x1c));
          uVar42 = (decltype(uVar42))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x1d));
          uVar36 = (decltype(uVar36))NEON_ucvtf((uint)(byte)param_1[5]);
          uVar44 = (decltype(uVar44))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x29));
          *puVar19 = uVar50;
          puVar19[1] = uVar56;
          puVar19[7] = uVar34;
          puVar19[8] = uVar42;
          uVar73 = (decltype(uVar73))NEON_scvtf(CONCAT44((int)sVar46,(int)sVar31),4);
          uVar27 = (decltype(uVar27))NEON_scvtf(CONCAT44((int)sVar52,(int)(short)uVar24),4);
          uVar28 = (decltype(uVar28))NEON_scvtf(CONCAT44((int)sVar39,(int)sVar38),4);
          puVar19[0xe] = uVar36;
          puVar19[0xf] = uVar44;
          *(undefined8 *)(puVar19 + 3) = uVar73;
          *(undefined8 *)(puVar19 + 10) = uVar27;
          *(undefined8 *)(puVar19 + 0x11) = uVar28;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[1];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 9);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 10);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          puVar19[2] = uVar29;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x14);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x15);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x16);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            puVar19[9] = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[4];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x21);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x22);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
            puVar19[9] = 0xffffffff;
          }
          puVar19[0x10] = uVar29;
          FUN_004e3690(param_1);
          break;
        case 0x38:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x40);
          uVar73 = (decltype(uVar73))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0xe),
                                       (int)*(short *)((long)param_1 + 0xc)),4);
          uVar27 = (decltype(uVar27))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x16),
                                       (int)*(short *)((long)param_1 + 0x14)),4);
          uVar28 = (decltype(uVar28))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x1e),
                                       (int)*(short *)((long)param_1 + 0x1c)),4);
          uVar57 = (decltype(uVar57))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x26),
                                       (int)*(short *)((long)param_1 + 0x24)),4);
          *(undefined8 *)(pfVar20 + 1) = uVar73;
          *(undefined8 *)(pfVar20 + 5) = uVar27;
          *(undefined8 *)(pfVar20 + 9) = uVar28;
          *(undefined8 *)(pfVar20 + 0xd) = uVar57;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          *pfVar20 = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[4] = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[3] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[8] = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[4] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[0xc] = fVar75;
          uVar61 = *(undefined2 *)(puVar8 + 0x24);
          bVar63 = 0xff;
          goto LAB_004dbe18;
        case 0x3c:
          puVar19 = (undefined4 *)xpLibgpu_GetGuMemory(0x70);
          uVar3 = *(ushort *)((long)param_1 + 0x1e);
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = uVar3 >> 5 & 3;
          *(uint *)puVar8 = uVar3 >> 7 & 3;
          *(ushort *)(puVar8 + 6) = (uVar3 & 0xf) << 6;
          uVar29 = uVar3 >> 2 & 0x200 | (uVar3 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar3 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          sVar31 = *(short *)((long)param_1 + 0xc);
          uVar24 = param_1[3];
          sVar38 = *(short *)((long)param_1 + 0x24);
          uVar26 = param_1[6];
          sVar46 = *(short *)((long)param_1 + 0xe);
          sVar52 = *(short *)((long)param_1 + 0x1a);
          sVar39 = *(short *)((long)param_1 + 0x26);
          sVar47 = *(short *)((long)param_1 + 0x32);
          uVar34 = (decltype(uVar34))NEON_ucvtf((uint)(byte)param_1[2]);
          uVar42 = (decltype(uVar42))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          uVar49 = (decltype(uVar49))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x1c));
          uVar55 = (decltype(uVar55))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x1d));
          uVar36 = (decltype(uVar36))NEON_ucvtf((uint)(byte)param_1[5]);
          uVar44 = (decltype(uVar44))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x29));
          uVar50 = (decltype(uVar50))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x34));
          uVar56 = (decltype(uVar56))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x35));
          *puVar19 = uVar34;
          puVar19[1] = uVar42;
          puVar19[7] = uVar49;
          puVar19[8] = uVar55;
          uVar73 = (decltype(uVar73))NEON_scvtf(CONCAT44((int)sVar46,(int)sVar31),4);
          uVar27 = (decltype(uVar27))NEON_scvtf(CONCAT44((int)sVar52,(int)(short)uVar24),4);
          uVar28 = (decltype(uVar28))NEON_scvtf(CONCAT44((int)sVar39,(int)sVar38),4);
          uVar57 = (decltype(uVar57))NEON_scvtf(CONCAT44((int)sVar47,(int)(short)uVar26),4);
          puVar19[0xe] = uVar36;
          puVar19[0xf] = uVar44;
          puVar19[0x15] = uVar50;
          puVar19[0x16] = uVar56;
          *(undefined8 *)(puVar19 + 3) = uVar73;
          *(undefined8 *)(puVar19 + 10) = uVar27;
          *(undefined8 *)(puVar19 + 0x11) = uVar28;
          *(undefined8 *)(puVar19 + 0x18) = uVar57;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[1];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 9);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 10);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          puVar19[2] = uVar29;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x14);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x15);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x16);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            puVar19[9] = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[4];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x21);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x22);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            puVar19[0x10] = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x2c);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x2d);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x2e);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
            puVar19[9] = 0xffffffff;
            puVar19[0x10] = 0xffffffff;
          }
          puVar19[0x17] = uVar29;
          FUN_004e3aec(param_1);
          break;
        case 0x40:
          puVar17 = (undefined8 *)xpLibgpu_GetGuMemory(0x18);
          uVar73 = (decltype(uVar73))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0xe),
                                       (int)*(short *)((long)param_1 + 0xc)),4);
          uVar27 = (decltype(uVar27))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x12),(int)(short)param_1[2])
                              ,4);
          *puVar17 = (undefined8)(uVar73);
          *(undefined8 *)((long)puVar17 + 0xc) = uVar27;
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          uVar29 = (decltype(uVar29))lift_load(&DAT_00bf600c, 0, 8);
          lift_icall((void *)(**(long **)puVar9 + 0x30), *(long **)puVar9,puVar8);
          puVar16 = (undefined8 *)lift_icall((void *)(**(long **)puVar9 + 0x38), *(long **)puVar9);
          puVar6 = (decltype(puVar6))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
          fVar76 = (float)*puVar17;
          fVar75 = lift_f32hi((uint64_t)(*puVar17));
          uVar73 = **(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
          *(char *)(puVar16 + 1) = (char)uVar29;
          uVar59 = (undefined1)(uVar29 >> 8);
          *(undefined1 *)((long)puVar16 + 9) = uVar59;
          uVar60 = (undefined1)(uVar29 >> 0x10);
          *(undefined1 *)((long)puVar16 + 10) = uVar60;
          uVar73 = (decltype(uVar73))NEON_ucvtf(uVar73,4);
          uVar62 = (undefined1)(uVar29 >> 0x18);
          *(undefined1 *)((long)puVar16 + 0xb) = uVar62;
          *puVar16 = CONCAT44((fVar75 + fVar75) / lift_f32hi((uint64_t)(uVar73)) + fVar74,
                              (fVar76 + fVar76) / lift_f32lo((uint64_t)(uVar73)) + fVar72);
          uVar73 = **(undefined8 **)puVar6;
          fVar76 = lift_f32lo(*(undefined8 *)((long)puVar17 + 0xc));
          fVar75 = lift_f32hi((uint64_t)(*(undefined8 *)((long)puVar17 + 0xc)));
          *(char *)((long)puVar16 + 0x1c) = (char)uVar29;
          *(undefined1 *)((long)puVar16 + 0x1d) = uVar59;
          uVar73 = (decltype(uVar73))NEON_ucvtf(uVar73,4);
          *(undefined1 *)((long)puVar16 + 0x1e) = uVar60;
          *(ulong *)((long)puVar16 + 0x14) =
               CONCAT44((fVar75 + fVar75) / lift_f32hi((uint64_t)(uVar73)) + fVar74,
                        (fVar76 + fVar76) / lift_f32lo((uint64_t)(uVar73)) + fVar72);
          *(undefined1 *)((long)puVar16 + 0x1f) = uVar62;
          lift_icall((void *)(**(long **)puVar9 + 0x48), *(long **)puVar9,3,2);
          param_4 = (void *)0x1;
          glColorMask(1,1,1);
          glGetError();
          break;
        case 0x48:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x24);
          uVar73 = (decltype(uVar73))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0xe),
                                       (int)*(short *)((long)param_1 + 0xc)),4);
          uVar27 = (decltype(uVar27))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x12),(int)(short)param_1[2])
                              ,4);
          uVar28 = (decltype(uVar28))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x16),
                                       (int)*(short *)((long)param_1 + 0x14)),4);
          *(undefined8 *)pfVar20 = uVar73;
          *(undefined8 *)(pfVar20 + 3) = uVar27;
          *(undefined8 *)(pfVar20 + 6) = uVar28;
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          iVar14 = 2;
          iVar22 = 3;
          goto LAB_004dbe2c;
        case 0x4c:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x30);
          uVar73 = (decltype(uVar73))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0xe),
                                       (int)*(short *)((long)param_1 + 0xc)),4);
          uVar27 = (decltype(uVar27))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x12),(int)(short)param_1[2])
                              ,4);
          uVar28 = (decltype(uVar28))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x16),
                                       (int)*(short *)((long)param_1 + 0x14)),4);
          uVar57 = (decltype(uVar57))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x1a),(int)(short)param_1[3])
                              ,4);
          *(undefined8 *)pfVar20 = uVar73;
          *(undefined8 *)(pfVar20 + 3) = uVar27;
          *(undefined8 *)(pfVar20 + 6) = uVar28;
          *(undefined8 *)(pfVar20 + 9) = uVar57;
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          iVar14 = 2;
          goto LAB_004dbe28;
        case 0x50:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x20);
          uVar73 = (decltype(uVar73))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0xe),
                                       (int)*(short *)((long)param_1 + 0xc)),4);
          uVar27 = (decltype(uVar27))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x16),
                                       (int)*(short *)((long)param_1 + 0x14)),4);
          *(undefined8 *)(pfVar20 + 1) = uVar73;
          *(undefined8 *)(pfVar20 + 5) = uVar27;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          *pfVar20 = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[4] = fVar75;
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar14 = 1;
          iVar21 = 0x80011c;
          iVar22 = 2;
          goto LAB_004dbe2c;
        case 0x58:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x30);
          uVar73 = (decltype(uVar73))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0xe),
                                       (int)*(short *)((long)param_1 + 0xc)),4);
          uVar27 = (decltype(uVar27))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x16),
                                       (int)*(short *)((long)param_1 + 0x14)),4);
          uVar28 = (decltype(uVar28))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x1e),
                                       (int)*(short *)((long)param_1 + 0x1c)),4);
          *(undefined8 *)(pfVar20 + 1) = uVar73;
          *(undefined8 *)(pfVar20 + 5) = uVar27;
          *(undefined8 *)(pfVar20 + 9) = uVar28;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          *pfVar20 = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[4] = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[3] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[8] = fVar75;
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar14 = 2;
          iVar21 = 0x80011c;
          iVar22 = 3;
          goto LAB_004dbe2c;
        case 0x5c:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x40);
          uVar73 = (decltype(uVar73))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0xe),
                                       (int)*(short *)((long)param_1 + 0xc)),4);
          uVar27 = (decltype(uVar27))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x16),
                                       (int)*(short *)((long)param_1 + 0x14)),4);
          uVar28 = (decltype(uVar28))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x1e),
                                       (int)*(short *)((long)param_1 + 0x1c)),4);
          uVar57 = (decltype(uVar57))NEON_scvtf(CONCAT44((int)*(short *)((long)param_1 + 0x26),
                                       (int)*(short *)((long)param_1 + 0x24)),4);
          *(undefined8 *)(pfVar20 + 1) = uVar73;
          *(undefined8 *)(pfVar20 + 5) = uVar27;
          *(undefined8 *)(pfVar20 + 9) = uVar28;
          *(undefined8 *)(pfVar20 + 0xd) = uVar57;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          *pfVar20 = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[4] = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[3] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[8] = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[4] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[0xc] = fVar75;
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar14 = 2;
          goto LAB_004dbe20;
        case 0x60:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x18);
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar46 = *(short *)((long)param_1 + 0x12);
          *pfVar20 = (float)(int)sVar31;
          pfVar20[1] = (float)(int)sVar38;
          pfVar20[3] = (float)(int)sVar31 + (float)(int)(short)uVar24;
          pfVar20[4] = (float)(int)sVar38 + (float)(int)sVar46;
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          iVar14 = 6;
          iVar22 = 2;
          goto LAB_004dbe2c;
        case 100:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x28);
          sVar46 = *(short *)((long)param_1 + 0x14);
          sVar52 = *(short *)((long)param_1 + 0x16);
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          fVar75 = (float)NEON_ucvtf((uint)(byte)param_1[2]);
          fVar76 = (float)NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          *pfVar20 = fVar75;
          pfVar20[1] = fVar76;
          pfVar20[2] = (float)(int)sVar31;
          pfVar20[3] = (float)(int)sVar38;
          pfVar20[7] = (float)(int)sVar46 + (float)(int)sVar31;
          pfVar20[8] = (float)(int)sVar52 + (float)(int)sVar38;
          pfVar20[5] = fVar75 + (float)(int)sVar46;
          pfVar20[6] = fVar76 + (float)(int)sVar52;
          FUN_004e3c78((long)(param_1), (void *)(pfVar20));
          break;
        case 0x68:
          puVar17 = (undefined8 *)xpLibgpu_GetGuMemory(0x50);
          uVar23 = (uint)param_1[2];
          uVar3 = (ushort)param_1[2];
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = (ushort)(uVar23 >> 5) & 3;
          *(uint *)puVar8 = uVar23 >> 7 & 3;
          *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
          uVar29 = uVar23 >> 2 & 0x200 | (uVar23 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar23 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          auVar37 = NEON_ext(*(undefined1 (*) [16])((long)param_1 + 0x14),
                             *(undefined1 (*) [16])((long)param_1 + 0x14),8,1);
          auVar45 = NEON_ext(*(undefined1 (*) [16])((long)param_1 + 0x24),
                             *(undefined1 (*) [16])((long)param_1 + 0x24),8,1);
          auVar51 = NEON_ext(*(undefined1 (*) [16])((long)param_1 + 0x34),
                             *(undefined1 (*) [16])((long)param_1 + 0x34),8,1);
          auVar58 = NEON_ext(*(undefined1 (*) [16])((long)param_1 + 0x44),
                             *(undefined1 (*) [16])((long)param_1 + 0x44),8,1);
          puVar17[1] = (undefined8)(LIFT_LANE(auVar37, 8, 8));
          *puVar17 = (undefined8)(LIFT_LANE(auVar37, 0, 8));
          *(long *)((long)puVar17 + 0x1c) = LIFT_LANE(auVar45, 8, 8);
          *(long *)((long)puVar17 + 0x14) = LIFT_LANE(auVar45, 0, 8);
          puVar17[6] = (undefined8)(LIFT_LANE(auVar51, 8, 8));
          puVar17[5] = (undefined8)(LIFT_LANE(auVar51, 0, 8));
          *(long *)((long)puVar17 + 0x44) = LIFT_LANE(auVar58, 8, 8);
          *(long *)((long)puVar17 + 0x3c) = LIFT_LANE(auVar58, 0, 8);
          FUN_004e4b58((long)(param_1), (undefined8 *)(puVar17));
          break;
        case 0x6c:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x28);
          fVar77 = *(float *)(param_1 + 3);
          fVar78 = *(float *)((long)param_1 + 0x1c);
          fVar35 = *(float *)(param_1 + 4);
          fVar43 = *(float *)((long)param_1 + 0x24);
          fVar75 = *(float *)(param_1 + 2);
          fVar76 = *(float *)((long)param_1 + 0x14);
          *pfVar20 = fVar77;
          pfVar20[1] = fVar78;
          pfVar20[2] = fVar75;
          pfVar20[3] = fVar76;
          pfVar20[7] = fVar35 + fVar75;
          pfVar20[8] = fVar43 + fVar76;
          pfVar20[5] = fVar77 + fVar35;
          pfVar20[6] = fVar78 + fVar43;
          FUN_004e3ef4((long)(param_1), (void *)(pfVar20));
          break;
        case 0x70:
          puVar15 = (uint *)xpLibgpu_GetGuMemory(0x30);
          uVar24 = param_1[3];
          uVar73 = *(undefined8 *)((long)param_1 + 0x24);
          *(undefined8 *)(puVar15 + 1) = *(undefined8 *)((long)param_1 + 0xc);
          *(ulong *)(puVar15 + 5) = uVar24;
          *(undefined8 *)(puVar15 + 9) = uVar73;
          if (puVar8[0x22] == '\0') {
            uVar29 = (uint3)param_1[1] | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          *puVar15 = uVar29;
          if (puVar8[0x22] == '\0') {
            uVar29 = *(uint3 *)((long)param_1 + 0x14) | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          puVar15[4] = uVar29;
          if (puVar8[0x22] == '\0') {
            uVar29 = (uint3)param_1[4] | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          puVar15[8] = uVar29;
          uVar61 = *(undefined2 *)(puVar8 + 0x24);
          bVar63 = *(byte *)((long)param_1 + 0x17);
LAB_004dd6c4:
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(uVar61), (uint)(bVar63));
          iVar21 = 0x80011c;
LAB_004dd6d4:
          iVar14 = 3;
          iVar22 = 3;
LAB_004dd6d8:
          subGuMDrawArray(iVar14,iVar21,iVar22,param_4,puVar15);
          break;
        case 0x74:
          puVar17 = (undefined8 *)xpLibgpu_GetGuMemory(0x54);
          uVar23 = (uint)param_1[2];
          uVar3 = (ushort)param_1[2];
          *(ushort *)(puVar8 + 4) = uVar3;
          uVar29 = uVar23 >> 2 & 0x200 | (uVar23 >> 4 & 1) << 8;
          *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
          *(ushort *)(puVar8 + 0x24) = (ushort)(uVar23 >> 5) & 3;
          *(uint *)puVar8 = uVar23 >> 7 & 3;
          puVar8[0x31] = (uVar23 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          uVar24 = param_1[5];
          uVar26 = param_1[6];
          uVar73 = *(undefined8 *)((long)param_1 + 0x44);
          uVar27 = *(undefined8 *)((long)param_1 + 0x14);
          uVar28 = *(undefined8 *)((long)param_1 + 0x3c);
          *puVar17 = (undefined8)(*(undefined8 *)((long)param_1 + 0x1c));
          *(ulong *)((long)puVar17 + 0x1c) = uVar26;
          puVar17[7] = (undefined8)(uVar73);
          *(undefined8 *)((long)puVar17 + 0xc) = uVar27;
          puVar17[5] = (undefined8)(uVar24);
          *(undefined8 *)((long)puVar17 + 0x44) = uVar28;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[1];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 9);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 10);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          *(uint *)(puVar17 + 1) = uVar29;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x24);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x25);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x26);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            *(uint *)((long)puVar17 + 0x24) = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[7];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x39);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x3a);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
            *(undefined4 *)((long)puVar17 + 0x24) = 0xffffffff;
          }
          *(uint *)(puVar17 + 8) = uVar29;
          FUN_004e4170(param_1);
          break;
        case 0x78:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x40);
          uVar24 = param_1[3];
          uVar73 = *(undefined8 *)((long)param_1 + 0x24);
          uVar26 = param_1[6];
          *(undefined8 *)(pfVar20 + 1) = *(undefined8 *)((long)param_1 + 0xc);
          *(ulong *)(pfVar20 + 5) = uVar24;
          *(undefined8 *)(pfVar20 + 9) = uVar73;
          *(ulong *)(pfVar20 + 0xd) = uVar26;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          *pfVar20 = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)(*(uint3 *)((long)param_1 + 0x14) | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[4] = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[4] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[8] = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)(*(uint3 *)((long)param_1 + 0x2c) | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[0xc] = fVar75;
          uVar61 = *(undefined2 *)(puVar8 + 0x24);
          bVar63 = *(byte *)((long)param_1 + 0x17);
LAB_004dbe18:
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(uVar61), (uint)(bVar63));
          iVar14 = 4;
LAB_004dbe20:
          iVar21 = 0x80011c;
LAB_004dbe28:
          iVar22 = 4;
LAB_004dbe2c:
          subGuDrawArray(iVar14,iVar21,iVar22,param_4,pfVar20);
          break;
        case 0x7c:
          puVar17 = (undefined8 *)xpLibgpu_GetGuMemory(0x70);
          uVar23 = (uint)param_1[2];
          uVar3 = (ushort)param_1[2];
          *(ushort *)(puVar8 + 4) = uVar3;
          uVar29 = uVar23 >> 2 & 0x200 | (uVar23 >> 4 & 1) << 8;
          *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
          *(ushort *)(puVar8 + 0x24) = (ushort)(uVar23 >> 5) & 3;
          *(uint *)puVar8 = uVar23 >> 7 & 3;
          puVar8[0x31] = (uVar23 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          uVar24 = param_1[5];
          uVar1 = param_1[6];
          uVar73 = *(undefined8 *)((long)param_1 + 0x44);
          uVar26 = param_1[10];
          uVar2 = param_1[0xb];
          uVar27 = *(undefined8 *)((long)param_1 + 0x14);
          uVar28 = *(undefined8 *)((long)param_1 + 0x3c);
          *puVar17 = (undefined8)(*(undefined8 *)((long)param_1 + 0x1c));
          *(ulong *)((long)puVar17 + 0x1c) = uVar1;
          puVar17[7] = (undefined8)(uVar73);
          *(ulong *)((long)puVar17 + 0x54) = uVar2;
          *(undefined8 *)((long)puVar17 + 0xc) = uVar27;
          puVar17[5] = (undefined8)(uVar24);
          *(undefined8 *)((long)puVar17 + 0x44) = uVar28;
          puVar17[0xc] = (undefined8)(uVar26);
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[1];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 9);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 10);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          *(uint *)(puVar17 + 1) = uVar29;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x24);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x25);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x26);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            *(uint *)((long)puVar17 + 0x24) = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[7];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x39);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x3a);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            *(uint *)(puVar17 + 8) = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x4c);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x4d);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x4e);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
            *(undefined4 *)((long)puVar17 + 0x24) = 0xffffffff;
            *(undefined4 *)(puVar17 + 8) = 0xffffffff;
          }
          *(uint *)((long)puVar17 + 0x5c) = uVar29;
          FUN_004e4558(param_1);
          break;
        case 0xe1:
          if ((*param_1 & 3) == 2) {
            *(ushort *)(puVar8 + 0x1c) = (ushort)param_1[1] & 0x200;
            *(ushort *)(puVar8 + 0x1e) = (ushort)param_1[1] & 0x400;
            uVar24 = param_1[1];
            uVar23 = (uint)uVar24;
            puVar8[0x31] = 0;
            *(short *)(puVar8 + 4) = (short)(uVar23 & 0x9ff);
            *(uint *)puVar8 = uVar23 >> 7 & 3;
            uVar29 = uVar23 >> 2 & 0x200 | ((uVar23 & 0x9ff) >> 4 & 1) << 8;
            *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
            *(ushort *)(puVar8 + 0x24) = (ushort)((uVar23 & 0xffff) >> 5) & 3;
            *(short *)(puVar8 + 8) = (short)uVar29;
            *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | (ushort)uVar24 & 0xf;
            uVar29 = *(uint *)((long)param_1 + 0xc) >> 0xc;
            *(ushort *)(puVar8 + 0x14) = (ushort)uVar29 & 0xf8;
            uVar23 = *(uint *)((long)param_1 + 0xc) >> 7;
            *(ushort *)(puVar8 + 0x12) = (ushort)uVar23 & 0xf8;
            uVar30 = -(*(uint *)((long)param_1 + 0xc) >> 2 & 0x3ffffff8);
            *(ushort *)(puVar8 + 0x18) = (ushort)uVar30 & 0xf8;
            uVar4 = (uint)*(ushort *)((long)param_1 + 0xc) * -8;
            *(ushort *)(puVar8 + 0x16) = (ushort)uVar4 & 0xf8;
            if (((uVar30 | uVar23 | uVar29 | uVar4) & 0xf8) != 0) goto LAB_004dc318;
LAB_004dcc94:
            plVar18 = (long *)(*(long **)puVar9);
            puVar8[0x1a] = 0;
            goto LAB_004dcc9c;
          }
          uVar24 = param_1[1];
          uVar23 = (uint)uVar24;
          puVar8[0x31] = 0;
          *(short *)(puVar8 + 4) = (short)(uVar23 & 0x9ff);
          *(uint *)puVar8 = uVar23 >> 7 & 3;
          uVar29 = uVar23 >> 2 & 0x200 | ((uVar23 & 0x9ff) >> 4 & 1) << 8;
          *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
          *(ushort *)(puVar8 + 0x24) = (ushort)((uVar23 & 0xffff) >> 5) & 3;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | (ushort)uVar24 & 0xf;
          break;
        case 0xe2:
          uVar29 = (uint)param_1[1];
          uVar23 = -(uVar29 >> 2 & 0x3ffffff8);
          *(ushort *)(puVar8 + 0x12) = (ushort)(uVar29 >> 7) & 0xf8;
          *(ushort *)(puVar8 + 0x14) = (ushort)(uVar29 >> 0xc) & 0xf8;
          *(ushort *)(puVar8 + 0x16) = (ushort)(uVar29 * -8) & 0xf8;
          *(ushort *)(puVar8 + 0x18) = (ushort)uVar23 & 0xf8;
          if (((uVar29 >> 7 | uVar29 >> 0xc | uVar29 * -8 | uVar23) & 0xf8) == 0) goto LAB_004dcc94;
LAB_004dc318:
          plVar18 = (long *)(*(long **)puVar9);
          puVar8[0x1a] = 1;
          pcVar25 = (code *)(*(void **)(*plVar18 + 0x98));
LAB_004dc32c:
          lift_fcall((unsigned long)((unsigned long)pcVar25), plVar18,1);
          break;
        case 0xe6:
        case 0xf1:
          break;
        case 0xf0:
          FUN_004e51fc((long)(param_1));
          break;
        case 0xf2:
          iVar21 = *(int *)((long)param_1 + 0xc);
          uVar29 = *(uint *)lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8);
          *(undefined4 *)lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8) = 0xffffffff;
          *(undefined **)puVar6 = puVar10 + (ulong)(iVar21 != 0) * 0x18;
          xpLibgpu_BuffersSet(uVar29);
          break;
        case 0xf3:
          local_9e = (undefined2)*(undefined4 *)((long)param_1 + 0xc);
          local_a0 = (undefined2)((uint)*(undefined4 *)((long)param_1 + 0xc) >> 0x10);
          local_9a = (undefined2)param_1[2];
          local_9c = (undefined2)(param_1[2] >> 0x10);
          XpPs1VRam_moveImage((PS1_RECT *)&local_a0,(uint)*(ushort *)((long)param_1 + 0x14),
                     (uint)(ushort)param_1[3]);
          break;
        case 0xf4:
          if ((void *)param_1[2] != (void *)0x0) {
            lift_fcall((unsigned long)(param_1[2]), param_1[3]);
          }
          plVar18 = (long *)(*(long **)puVar9);
LAB_004dcc9c:
          pcVar25 = (code *)(*(void **)(*plVar18 + 0x98));
          goto LAB_004dcccc;
        case 0xf5:
          if ((0 < (int)*(uint *)((long)param_1 + 0xc)) &&
             ((*(uint *)((long)param_1 + 0xc) & 1) != 0)) {
            plVar18 = (long *)(*(long **)puVar9);
            puVar8[0x31] = 0;
            pcVar25 = (code *)(*(void **)(*plVar18 + 0x90));
            goto LAB_004dc32c;
          }
          plVar18 = (long *)(*(long **)puVar9);
          puVar8[0x31] = 1;
          pcVar25 = (code *)(*(void **)(*plVar18 + 0x90));
LAB_004dcccc:
          lift_fcall((unsigned long)((unsigned long)pcVar25), plVar18,0);
          break;
        case 0xf7:
          uVar36 = 1;
          if (*(int *)((long)param_1 + 0xc) != 0) {
            uVar36 = 2;
          }
          *(undefined4 *)(puVar8 + 0x28) = uVar36;
        }
switchD_004dbe9c_caseD_e6:
        param_1 = (ulong *)(*param_1 & 0xfffffffffffffffc);
      } while (param_1 != (ulong *)0x0);
      break;
    case 1:
      do {
        if ((*param_1 & 3) == 0) goto switchD_004dd904_caseD_e6;
        bVar63 = *(byte *)((long)param_1 + 0xb);
        uVar23 = (uint)(char)bVar63;
        uVar29 = uVar23;
        if (-1 < (char)bVar63) {
          uVar29 = (int)(char)bVar63 & 0xfffffffc;
          if (puVar8[0x21] != '\0') {
            uVar23 = uVar23 | 2;
            *(byte *)((long)param_1 + 0xb) = (byte)uVar23;
          }
          puVar8[0x20] = (byte)(uVar23 >> 1) & 1;
          puVar8[0x22] = *(byte *)((long)param_1 + 0xb) & 1;
        }
        puVar6 = (decltype(puVar6))lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8);
        switch(uVar29 & 0xff) {
        case 0x10:
          FUN_004e57a4((long)(param_1));
          break;
        default:
          if ((*param_1 & 3) != 0) goto LAB_004e33b0;
          break;
        case 0x14:
          FUN_004e5f6c((undefined8 *)(param_1));
          break;
        case 0x1c:
          FUN_004e52d8((undefined8 *)(param_1));
          break;
        case 0x20:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x24);
          sVar46 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar52 = *(short *)((long)param_1 + 0x12);
          sVar31 = *(short *)((long)param_1 + 0x14);
          sVar38 = *(short *)((long)param_1 + 0x16);
          *pfVar20 = fVar77 + (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[1] = fVar78 + (float)(int)sVar46;
          pfVar20[3] = fVar77 + (float)(int)(short)uVar24;
          pfVar20[4] = fVar78 + (float)(int)sVar52;
          pfVar20[6] = fVar77 + (float)(int)sVar31;
          pfVar20[7] = fVar78 + (float)(int)sVar38;
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          goto LAB_004df440;
        case 0x24:
          puVar19 = (undefined4 *)xpLibgpu_GetGuMemory(0x3c);
          uVar3 = *(ushort *)((long)param_1 + 0x1a);
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = uVar3 >> 5 & 3;
          *(uint *)puVar8 = uVar3 >> 7 & 3;
          *(ushort *)(puVar8 + 6) = (uVar3 & 0xf) << 6;
          uVar29 = uVar3 >> 2 & 0x200 | (uVar3 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar3 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          sVar46 = *(short *)((long)param_1 + 0x14);
          sVar52 = *(short *)((long)param_1 + 0x16);
          sVar39 = *(short *)((long)param_1 + 0x1c);
          sVar47 = *(short *)((long)param_1 + 0x1e);
          uVar50 = (decltype(uVar50))NEON_ucvtf((uint)(byte)param_1[2]);
          uVar56 = (decltype(uVar56))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          uVar34 = (decltype(uVar34))NEON_ucvtf((uint)(byte)param_1[3]);
          uVar42 = (decltype(uVar42))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x19));
          uVar36 = (decltype(uVar36))NEON_ucvtf((uint)(byte)param_1[4]);
          uVar44 = (decltype(uVar44))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x21));
          *puVar19 = uVar50;
          puVar19[1] = uVar56;
          puVar19[5] = uVar34;
          puVar19[6] = uVar42;
          puVar19[10] = uVar36;
          puVar19[0xb] = uVar44;
          puVar19[2] = fVar77 + (float)(int)sVar31;
          puVar19[3] = fVar78 + (float)(int)sVar38;
          puVar19[7] = fVar77 + (float)(int)sVar46;
          puVar19[8] = fVar78 + (float)(int)sVar52;
          puVar19[0xc] = fVar77 + (float)(int)sVar39;
          puVar19[0xd] = fVar78 + (float)(int)sVar47;
          FUN_004e33f0((long)(param_1), (void *)(puVar19));
          break;
        case 0x28:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x30);
          sVar52 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar39 = *(short *)((long)param_1 + 0x12);
          sVar31 = *(short *)((long)param_1 + 0x14);
          sVar38 = *(short *)((long)param_1 + 0x16);
          uVar26 = param_1[3];
          sVar46 = *(short *)((long)param_1 + 0x1a);
          *pfVar20 = fVar77 + (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[1] = fVar78 + (float)(int)sVar52;
          pfVar20[3] = fVar77 + (float)(int)(short)uVar24;
          pfVar20[4] = fVar78 + (float)(int)sVar39;
          pfVar20[6] = fVar77 + (float)(int)sVar31;
          pfVar20[7] = fVar78 + (float)(int)sVar38;
          pfVar20[9] = fVar77 + (float)(int)(short)uVar26;
          pfVar20[10] = fVar78 + (float)(int)sVar46;
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          iVar14 = 4;
          iVar22 = 4;
          goto LAB_004df444;
        case 0x2c:
          puVar19 = (undefined4 *)xpLibgpu_GetGuMemory(0x50);
          uVar3 = *(ushort *)((long)param_1 + 0x1a);
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = uVar3 >> 5 & 3;
          *(uint *)puVar8 = uVar3 >> 7 & 3;
          *(ushort *)(puVar8 + 6) = (uVar3 & 0xf) << 6;
          uVar29 = uVar3 >> 2 & 0x200 | (uVar3 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar3 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          sVar46 = *(short *)((long)param_1 + 0x14);
          sVar52 = *(short *)((long)param_1 + 0x16);
          sVar39 = *(short *)((long)param_1 + 0x1c);
          sVar47 = *(short *)((long)param_1 + 0x1e);
          sVar53 = *(short *)((long)param_1 + 0x24);
          sVar79 = *(short *)((long)param_1 + 0x26);
          uVar34 = (decltype(uVar34))NEON_ucvtf((uint)(byte)param_1[2]);
          uVar42 = (decltype(uVar42))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          uVar49 = (decltype(uVar49))NEON_ucvtf((uint)(byte)param_1[3]);
          uVar55 = (decltype(uVar55))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x19));
          uVar36 = (decltype(uVar36))NEON_ucvtf((uint)(byte)param_1[4]);
          uVar44 = (decltype(uVar44))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x21));
          uVar50 = (decltype(uVar50))NEON_ucvtf((uint)(byte)param_1[5]);
          uVar56 = (decltype(uVar56))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x29));
          *puVar19 = uVar34;
          puVar19[1] = uVar42;
          puVar19[5] = uVar49;
          puVar19[6] = uVar55;
          puVar19[10] = uVar36;
          puVar19[0xb] = uVar44;
          puVar19[0xf] = uVar50;
          puVar19[0x10] = uVar56;
          puVar19[2] = fVar77 + (float)(int)sVar31;
          puVar19[3] = fVar78 + (float)(int)sVar38;
          puVar19[7] = fVar77 + (float)(int)sVar46;
          puVar19[8] = fVar78 + (float)(int)sVar52;
          puVar19[0xc] = fVar77 + (float)(int)sVar39;
          puVar19[0xd] = fVar78 + (float)(int)sVar47;
          puVar19[0x11] = fVar77 + (float)(int)sVar53;
          puVar19[0x12] = fVar78 + (float)(int)sVar79;
          FUN_004e381c((long)(param_1), (void *)(puVar19));
          break;
        case 0x30:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x30);
          sVar46 = *(short *)((long)param_1 + 0xe);
          sVar52 = *(short *)((long)param_1 + 0x14);
          sVar39 = *(short *)((long)param_1 + 0x16);
          sVar31 = *(short *)((long)param_1 + 0x1c);
          sVar38 = *(short *)((long)param_1 + 0x1e);
          pfVar20[1] = fVar77 + (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[2] = fVar78 + (float)(int)sVar46;
          pfVar20[5] = fVar77 + (float)(int)sVar52;
          pfVar20[6] = fVar78 + (float)(int)sVar39;
          pfVar20[9] = fVar77 + (float)(int)sVar31;
          pfVar20[10] = fVar78 + (float)(int)sVar38;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          *pfVar20 = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[4] = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[3] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[8] = fVar75;
          uVar61 = *(undefined2 *)(puVar8 + 0x24);
          bVar63 = 0xff;
          goto LAB_004df430;
        case 0x34:
          puVar19 = (undefined4 *)xpLibgpu_GetGuMemory(0x54);
          uVar3 = *(ushort *)((long)param_1 + 0x1e);
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = uVar3 >> 5 & 3;
          *(uint *)puVar8 = uVar3 >> 7 & 3;
          *(ushort *)(puVar8 + 6) = (uVar3 & 0xf) << 6;
          uVar29 = uVar3 >> 2 & 0x200 | (uVar3 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar3 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[3];
          sVar46 = *(short *)((long)param_1 + 0x1a);
          sVar52 = *(short *)((long)param_1 + 0x24);
          sVar39 = *(short *)((long)param_1 + 0x26);
          uVar50 = (decltype(uVar50))NEON_ucvtf((uint)(byte)param_1[2]);
          uVar56 = (decltype(uVar56))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          uVar34 = (decltype(uVar34))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x1c));
          uVar42 = (decltype(uVar42))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x1d));
          uVar36 = (decltype(uVar36))NEON_ucvtf((uint)(byte)param_1[5]);
          uVar44 = (decltype(uVar44))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x29));
          *puVar19 = uVar50;
          puVar19[1] = uVar56;
          puVar19[7] = uVar34;
          puVar19[8] = uVar42;
          puVar19[3] = fVar77 + (float)(int)sVar31;
          puVar19[4] = fVar78 + (float)(int)sVar38;
          puVar19[10] = fVar77 + (float)(int)(short)uVar24;
          puVar19[0xb] = fVar78 + (float)(int)sVar46;
          puVar19[0x11] = fVar77 + (float)(int)sVar52;
          puVar19[0x12] = fVar78 + (float)(int)sVar39;
          puVar19[0xe] = uVar36;
          puVar19[0xf] = uVar44;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[1];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 9);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 10);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          puVar19[2] = uVar29;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x14);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x15);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x16);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            puVar19[9] = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[4];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x21);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x22);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
            puVar19[9] = 0xffffffff;
          }
          puVar19[0x10] = uVar29;
          FUN_004e3690(param_1);
          break;
        case 0x38:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x40);
          sVar39 = *(short *)((long)param_1 + 0xe);
          sVar47 = *(short *)((long)param_1 + 0x14);
          sVar53 = *(short *)((long)param_1 + 0x16);
          sVar31 = *(short *)((long)param_1 + 0x1c);
          sVar38 = *(short *)((long)param_1 + 0x1e);
          sVar46 = *(short *)((long)param_1 + 0x24);
          sVar52 = *(short *)((long)param_1 + 0x26);
          pfVar20[1] = fVar77 + (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[2] = fVar78 + (float)(int)sVar39;
          pfVar20[5] = fVar77 + (float)(int)sVar47;
          pfVar20[6] = fVar78 + (float)(int)sVar53;
          pfVar20[9] = fVar77 + (float)(int)sVar31;
          pfVar20[10] = fVar78 + (float)(int)sVar38;
          pfVar20[0xd] = fVar77 + (float)(int)sVar46;
          pfVar20[0xe] = fVar78 + (float)(int)sVar52;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          *pfVar20 = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[4] = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[3] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[8] = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[4] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[0xc] = fVar75;
          uVar61 = *(undefined2 *)(puVar8 + 0x24);
          bVar63 = 0xff;
          goto LAB_004dd880;
        case 0x3c:
          puVar19 = (undefined4 *)xpLibgpu_GetGuMemory(0x70);
          uVar3 = *(ushort *)((long)param_1 + 0x1e);
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = uVar3 >> 5 & 3;
          *(uint *)puVar8 = uVar3 >> 7 & 3;
          *(ushort *)(puVar8 + 6) = (uVar3 & 0xf) << 6;
          uVar29 = uVar3 >> 2 & 0x200 | (uVar3 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar3 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[3];
          sVar46 = *(short *)((long)param_1 + 0x1a);
          sVar52 = *(short *)((long)param_1 + 0x24);
          sVar39 = *(short *)((long)param_1 + 0x26);
          uVar26 = param_1[6];
          sVar47 = *(short *)((long)param_1 + 0x32);
          uVar34 = (decltype(uVar34))NEON_ucvtf((uint)(byte)param_1[2]);
          uVar42 = (decltype(uVar42))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          uVar49 = (decltype(uVar49))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x1c));
          uVar55 = (decltype(uVar55))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x1d));
          uVar36 = (decltype(uVar36))NEON_ucvtf((uint)(byte)param_1[5]);
          uVar44 = (decltype(uVar44))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x29));
          uVar50 = (decltype(uVar50))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x34));
          uVar56 = (decltype(uVar56))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x35));
          *puVar19 = uVar34;
          puVar19[1] = uVar42;
          puVar19[7] = uVar49;
          puVar19[8] = uVar55;
          puVar19[0xe] = uVar36;
          puVar19[0xf] = uVar44;
          puVar19[0x15] = uVar50;
          puVar19[0x16] = uVar56;
          puVar19[3] = fVar77 + (float)(int)sVar31;
          puVar19[4] = fVar78 + (float)(int)sVar38;
          puVar19[10] = fVar77 + (float)(int)(short)uVar24;
          puVar19[0xb] = fVar78 + (float)(int)sVar46;
          puVar19[0x11] = fVar77 + (float)(int)sVar52;
          puVar19[0x12] = fVar78 + (float)(int)sVar39;
          puVar19[0x18] = fVar77 + (float)(int)(short)uVar26;
          puVar19[0x19] = fVar78 + (float)(int)sVar47;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[1];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 9);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 10);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          puVar19[2] = uVar29;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x14);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x15);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x16);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            puVar19[9] = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[4];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x21);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x22);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            puVar19[0x10] = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x2c);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x2d);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x2e);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
            puVar19[9] = 0xffffffff;
            puVar19[0x10] = 0xffffffff;
          }
          puVar19[0x17] = uVar29;
          FUN_004e3aec(param_1);
          break;
        case 0x40:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x18);
          sVar31 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar38 = *(short *)((long)param_1 + 0x12);
          *pfVar20 = fVar77 + (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[1] = fVar78 + (float)(int)sVar31;
          pfVar20[3] = fVar77 + (float)(int)(short)uVar24;
          pfVar20[4] = fVar78 + (float)(int)sVar38;
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          uVar29 = (decltype(uVar29))lift_load(&DAT_00bf600c, 0, 8);
          lift_icall((void *)(**(long **)puVar9 + 0x30), *(long **)puVar9,puVar8);
          puVar17 = (undefined8 *)lift_icall((void *)(**(long **)puVar9 + 0x38), *(long **)puVar9);
          puVar6 = (decltype(puVar6))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
          fVar76 = lift_f32lo(*(undefined8 *)pfVar20);
          fVar75 = lift_f32hi((uint64_t)(*(undefined8 *)pfVar20));
          uVar73 = **(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
          *(char *)(puVar17 + 1) = (char)uVar29;
          uVar59 = (undefined1)(uVar29 >> 8);
          *(undefined1 *)((long)puVar17 + 9) = uVar59;
          uVar60 = (undefined1)(uVar29 >> 0x10);
          *(undefined1 *)((long)puVar17 + 10) = uVar60;
          uVar73 = (decltype(uVar73))NEON_ucvtf(uVar73,4);
          uVar62 = (undefined1)(uVar29 >> 0x18);
          *(undefined1 *)((long)puVar17 + 0xb) = uVar62;
          *puVar17 = CONCAT44((fVar75 + fVar75) / lift_f32hi((uint64_t)(uVar73)) + fVar74,
                              (fVar76 + fVar76) / lift_f32lo((uint64_t)(uVar73)) + fVar72);
          uVar73 = **(undefined8 **)puVar6;
          fVar76 = lift_f32lo(*(undefined8 *)(pfVar20 + 3));
          fVar75 = lift_f32hi((uint64_t)(*(undefined8 *)(pfVar20 + 3)));
          *(char *)((long)puVar17 + 0x1c) = (char)uVar29;
          *(undefined1 *)((long)puVar17 + 0x1d) = uVar59;
          uVar73 = (decltype(uVar73))NEON_ucvtf(uVar73,4);
          *(undefined1 *)((long)puVar17 + 0x1e) = uVar60;
          *(ulong *)((long)puVar17 + 0x14) =
               CONCAT44((fVar75 + fVar75) / lift_f32hi((uint64_t)(uVar73)) + fVar74,
                        (fVar76 + fVar76) / lift_f32lo((uint64_t)(uVar73)) + fVar72);
          *(undefined1 *)((long)puVar17 + 0x1f) = uVar62;
          lift_icall((void *)(**(long **)puVar9 + 0x48), *(long **)puVar9,3,2);
          param_4 = (void *)0x1;
          glColorMask(1,1,1);
          glGetError();
          break;
        case 0x48:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x24);
          sVar46 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar52 = *(short *)((long)param_1 + 0x12);
          sVar31 = *(short *)((long)param_1 + 0x14);
          sVar38 = *(short *)((long)param_1 + 0x16);
          *pfVar20 = fVar77 + (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[1] = fVar78 + (float)(int)sVar46;
          pfVar20[3] = fVar77 + (float)(int)(short)uVar24;
          pfVar20[4] = fVar78 + (float)(int)sVar52;
          pfVar20[6] = fVar77 + (float)(int)sVar31;
          pfVar20[7] = fVar78 + (float)(int)sVar38;
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          iVar14 = 2;
          iVar22 = 3;
          goto LAB_004dd894;
        case 0x4c:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x30);
          sVar52 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar39 = *(short *)((long)param_1 + 0x12);
          sVar31 = *(short *)((long)param_1 + 0x14);
          sVar38 = *(short *)((long)param_1 + 0x16);
          uVar26 = param_1[3];
          sVar46 = *(short *)((long)param_1 + 0x1a);
          *pfVar20 = fVar77 + (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[1] = fVar78 + (float)(int)sVar52;
          pfVar20[3] = fVar77 + (float)(int)(short)uVar24;
          pfVar20[4] = fVar78 + (float)(int)sVar39;
          pfVar20[6] = fVar77 + (float)(int)sVar31;
          pfVar20[7] = fVar78 + (float)(int)sVar38;
          pfVar20[9] = fVar77 + (float)(int)(short)uVar26;
          pfVar20[10] = fVar78 + (float)(int)sVar46;
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          iVar14 = 2;
          goto LAB_004dd890;
        case 0x50:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x20);
          sVar31 = *(short *)((long)param_1 + 0xe);
          sVar38 = *(short *)((long)param_1 + 0x14);
          sVar46 = *(short *)((long)param_1 + 0x16);
          pfVar20[1] = fVar77 + (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[2] = fVar78 + (float)(int)sVar31;
          pfVar20[5] = fVar77 + (float)(int)sVar38;
          pfVar20[6] = fVar78 + (float)(int)sVar46;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          *pfVar20 = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[4] = fVar75;
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar14 = 1;
          iVar21 = 0x80011c;
          iVar22 = 2;
          goto LAB_004dd894;
        case 0x58:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x30);
          sVar46 = *(short *)((long)param_1 + 0xe);
          sVar52 = *(short *)((long)param_1 + 0x14);
          sVar39 = *(short *)((long)param_1 + 0x16);
          sVar31 = *(short *)((long)param_1 + 0x1c);
          sVar38 = *(short *)((long)param_1 + 0x1e);
          pfVar20[1] = fVar77 + (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[2] = fVar78 + (float)(int)sVar46;
          pfVar20[5] = fVar77 + (float)(int)sVar52;
          pfVar20[6] = fVar78 + (float)(int)sVar39;
          pfVar20[9] = fVar77 + (float)(int)sVar31;
          pfVar20[10] = fVar78 + (float)(int)sVar38;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          *pfVar20 = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[4] = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[3] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[8] = fVar75;
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar14 = 2;
          iVar21 = 0x80011c;
          iVar22 = 3;
          goto LAB_004dd894;
        case 0x5c:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x40);
          sVar39 = *(short *)((long)param_1 + 0xe);
          sVar47 = *(short *)((long)param_1 + 0x14);
          sVar53 = *(short *)((long)param_1 + 0x16);
          sVar31 = *(short *)((long)param_1 + 0x1c);
          sVar38 = *(short *)((long)param_1 + 0x1e);
          sVar46 = *(short *)((long)param_1 + 0x24);
          sVar52 = *(short *)((long)param_1 + 0x26);
          pfVar20[1] = fVar77 + (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[2] = fVar78 + (float)(int)sVar39;
          pfVar20[5] = fVar77 + (float)(int)sVar47;
          pfVar20[6] = fVar78 + (float)(int)sVar53;
          pfVar20[9] = fVar77 + (float)(int)sVar31;
          pfVar20[10] = fVar78 + (float)(int)sVar38;
          pfVar20[0xd] = fVar77 + (float)(int)sVar46;
          pfVar20[0xe] = fVar78 + (float)(int)sVar52;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          *pfVar20 = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[4] = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[3] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[8] = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[4] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[0xc] = fVar75;
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar14 = 2;
          goto LAB_004dd888;
        case 0x60:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x18);
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar46 = *(short *)((long)param_1 + 0x12);
          *pfVar20 = fVar77 + (float)(int)sVar31;
          pfVar20[1] = fVar78 + (float)(int)sVar38;
          pfVar20[3] = (float)(int)sVar31 + (float)(int)(short)uVar24 + fVar77;
          pfVar20[4] = (float)(int)sVar38 + (float)(int)sVar46 + fVar78;
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          iVar14 = 6;
          iVar22 = 2;
          goto LAB_004dd894;
        case 100:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x28);
          sVar46 = *(short *)((long)param_1 + 0x14);
          sVar52 = *(short *)((long)param_1 + 0x16);
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          fVar75 = (float)NEON_ucvtf((uint)(byte)param_1[2]);
          fVar76 = (float)NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          *pfVar20 = fVar75;
          pfVar20[1] = fVar76;
          pfVar20[2] = fVar77 + (float)(int)sVar31;
          pfVar20[3] = fVar78 + (float)(int)sVar38;
          pfVar20[7] = (float)(int)sVar46 + (float)(int)sVar31 + fVar77;
          pfVar20[8] = (float)(int)sVar52 + (float)(int)sVar38 + fVar78;
          pfVar20[5] = fVar75 + (float)(int)sVar46;
          pfVar20[6] = fVar76 + (float)(int)sVar52;
          FUN_004e3c78((long)(param_1), (void *)(pfVar20));
          break;
        case 0x68:
          puVar17 = (undefined8 *)xpLibgpu_GetGuMemory(0x50);
          uVar23 = (uint)param_1[2];
          uVar3 = (ushort)param_1[2];
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = (ushort)(uVar23 >> 5) & 3;
          *(uint *)puVar8 = uVar23 >> 7 & 3;
          *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
          uVar29 = uVar23 >> 2 & 0x200 | (uVar23 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar23 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          fVar33 = *(float *)((long)param_1 + 0x14);
          fVar41 = *(float *)(param_1 + 3);
          fVar32 = *(float *)((long)param_1 + 0x24);
          fVar40 = *(float *)(param_1 + 5);
          fVar75 = *(float *)((long)param_1 + 0x34);
          fVar76 = *(float *)(param_1 + 7);
          fVar35 = *(float *)((long)param_1 + 0x44);
          fVar43 = *(float *)(param_1 + 9);
          uVar73 = *(undefined8 *)((long)param_1 + 0x2c);
          uVar27 = *(undefined8 *)((long)param_1 + 0x3c);
          uVar28 = *(undefined8 *)((long)param_1 + 0x4c);
          *puVar17 = (undefined8)(*(undefined8 *)((long)param_1 + 0x1c));
          *(undefined8 *)((long)puVar17 + 0x14) = uVar73;
          puVar17[5] = (undefined8)(uVar27);
          *(undefined8 *)((long)puVar17 + 0x3c) = uVar28;
          *(float *)(puVar17 + 1) = fVar33 + fVar77;
          *(float *)((long)puVar17 + 0xc) = fVar41 + fVar78;
          *(float *)((long)puVar17 + 0x1c) = fVar32 + fVar77;
          *(float *)(puVar17 + 4) = fVar40 + fVar78;
          *(float *)(puVar17 + 6) = fVar75 + fVar77;
          *(float *)((long)puVar17 + 0x34) = fVar76 + fVar78;
          *(float *)((long)puVar17 + 0x44) = fVar35 + fVar77;
          *(float *)(puVar17 + 9) = fVar43 + fVar78;
          FUN_004e4b58((long)(param_1), (undefined8 *)(puVar17));
          break;
        case 0x6c:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x28);
          fVar35 = *(float *)(param_1 + 3);
          fVar43 = *(float *)((long)param_1 + 0x1c);
          fVar33 = *(float *)(param_1 + 4);
          fVar41 = *(float *)((long)param_1 + 0x24);
          fVar75 = *(float *)(param_1 + 2);
          fVar76 = *(float *)((long)param_1 + 0x14);
          *pfVar20 = fVar35;
          pfVar20[1] = fVar43;
          pfVar20[2] = fVar75 + fVar77;
          pfVar20[3] = fVar76 + fVar78;
          pfVar20[7] = fVar33 + fVar75 + fVar77;
          pfVar20[8] = fVar41 + fVar76 + fVar78;
          pfVar20[5] = fVar35 + fVar33;
          pfVar20[6] = fVar43 + fVar41;
          FUN_004e3ef4((long)(param_1), (void *)(pfVar20));
          break;
        case 0x70:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x30);
          fVar35 = *(float *)(param_1 + 2);
          fVar43 = *(float *)(param_1 + 3);
          fVar33 = *(float *)((long)param_1 + 0x1c);
          fVar75 = *(float *)((long)param_1 + 0x24);
          fVar76 = *(float *)(param_1 + 5);
          pfVar20[1] = *(float *)((long)param_1 + 0xc) + fVar77;
          pfVar20[2] = fVar35 + fVar78;
          pfVar20[5] = fVar43 + fVar77;
          pfVar20[6] = fVar33 + fVar78;
          pfVar20[9] = fVar75 + fVar77;
          pfVar20[10] = fVar76 + fVar78;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          *pfVar20 = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)(*(uint3 *)((long)param_1 + 0x14) | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[4] = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[4] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[8] = fVar75;
          uVar61 = *(undefined2 *)(puVar8 + 0x24);
          bVar63 = *(byte *)((long)param_1 + 0x17);
LAB_004df430:
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(uVar61), (uint)(bVar63));
          iVar21 = 0x80011c;
LAB_004df440:
          iVar14 = 3;
          iVar22 = 3;
LAB_004df444:
          subGuMDrawArray(iVar14,iVar21,iVar22,param_4,pfVar20);
          break;
        case 0x74:
          puVar17 = (undefined8 *)xpLibgpu_GetGuMemory(0x54);
          uVar23 = (uint)param_1[2];
          uVar3 = (ushort)param_1[2];
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = (ushort)(uVar23 >> 5) & 3;
          *(uint *)puVar8 = uVar23 >> 7 & 3;
          *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
          uVar29 = uVar23 >> 2 & 0x200 | (uVar23 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar23 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          fVar35 = *(float *)((long)param_1 + 0x14);
          fVar43 = *(float *)(param_1 + 3);
          fVar33 = *(float *)(param_1 + 5);
          fVar41 = *(float *)((long)param_1 + 0x2c);
          fVar75 = *(float *)((long)param_1 + 0x3c);
          fVar76 = *(float *)(param_1 + 8);
          uVar24 = param_1[6];
          uVar73 = *(undefined8 *)((long)param_1 + 0x44);
          *puVar17 = (undefined8)(*(undefined8 *)((long)param_1 + 0x1c));
          *(ulong *)((long)puVar17 + 0x1c) = uVar24;
          *(float *)((long)puVar17 + 0xc) = fVar35 + fVar77;
          *(float *)(puVar17 + 2) = fVar43 + fVar78;
          *(float *)(puVar17 + 5) = fVar33 + fVar77;
          *(float *)((long)puVar17 + 0x2c) = fVar41 + fVar78;
          *(float *)((long)puVar17 + 0x44) = fVar75 + fVar77;
          *(float *)(puVar17 + 9) = fVar76 + fVar78;
          puVar17[7] = (undefined8)(uVar73);
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[1];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 9);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 10);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          *(uint *)(puVar17 + 1) = uVar29;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x24);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x25);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x26);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            *(uint *)((long)puVar17 + 0x24) = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[7];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x39);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x3a);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
            *(undefined4 *)((long)puVar17 + 0x24) = 0xffffffff;
          }
          *(uint *)(puVar17 + 8) = uVar29;
          FUN_004e4170(param_1);
          break;
        case 0x78:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x40);
          fVar33 = *(float *)(param_1 + 2);
          fVar41 = *(float *)(param_1 + 3);
          fVar32 = *(float *)((long)param_1 + 0x1c);
          fVar75 = *(float *)((long)param_1 + 0x24);
          fVar76 = *(float *)(param_1 + 5);
          fVar35 = *(float *)(param_1 + 6);
          fVar43 = *(float *)((long)param_1 + 0x34);
          pfVar20[1] = *(float *)((long)param_1 + 0xc) + fVar77;
          pfVar20[2] = fVar33 + fVar78;
          pfVar20[5] = fVar41 + fVar77;
          pfVar20[6] = fVar32 + fVar78;
          pfVar20[9] = fVar75 + fVar77;
          pfVar20[10] = fVar76 + fVar78;
          pfVar20[0xd] = fVar35 + fVar77;
          pfVar20[0xe] = fVar43 + fVar78;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          *pfVar20 = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)(*(uint3 *)((long)param_1 + 0x14) | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[4] = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)((uint3)param_1[4] | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[8] = fVar75;
          if (puVar8[0x22] == '\0') {
            fVar75 = (float)(*(uint3 *)((long)param_1 + 0x2c) | 0xff000000);
          }
          else {
            fVar75 = -NAN;
          }
          pfVar20[0xc] = fVar75;
          uVar61 = *(undefined2 *)(puVar8 + 0x24);
          bVar63 = *(byte *)((long)param_1 + 0x17);
LAB_004dd880:
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(uVar61), (uint)(bVar63));
          iVar14 = 4;
LAB_004dd888:
          iVar21 = 0x80011c;
LAB_004dd890:
          iVar22 = 4;
LAB_004dd894:
          subGuDrawArray(iVar14,iVar21,iVar22,param_4,pfVar20);
          break;
        case 0x7c:
          puVar17 = (undefined8 *)xpLibgpu_GetGuMemory(0x70);
          uVar23 = (uint)param_1[2];
          uVar3 = (ushort)param_1[2];
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = (ushort)(uVar23 >> 5) & 3;
          *(uint *)puVar8 = uVar23 >> 7 & 3;
          *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
          uVar29 = uVar23 >> 2 & 0x200 | (uVar23 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar23 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          fVar33 = *(float *)((long)param_1 + 0x14);
          fVar41 = *(float *)(param_1 + 3);
          fVar32 = *(float *)(param_1 + 5);
          fVar40 = *(float *)((long)param_1 + 0x2c);
          fVar75 = *(float *)((long)param_1 + 0x3c);
          fVar76 = *(float *)(param_1 + 8);
          fVar35 = *(float *)(param_1 + 10);
          fVar43 = *(float *)((long)param_1 + 0x54);
          uVar24 = param_1[6];
          uVar73 = *(undefined8 *)((long)param_1 + 0x44);
          uVar26 = param_1[0xb];
          *puVar17 = (undefined8)(*(undefined8 *)((long)param_1 + 0x1c));
          *(ulong *)((long)puVar17 + 0x1c) = uVar24;
          puVar17[7] = (undefined8)(uVar73);
          *(ulong *)((long)puVar17 + 0x54) = uVar26;
          *(float *)((long)puVar17 + 0xc) = fVar33 + fVar77;
          *(float *)(puVar17 + 2) = fVar41 + fVar78;
          *(float *)(puVar17 + 5) = fVar32 + fVar77;
          *(float *)((long)puVar17 + 0x2c) = fVar40 + fVar78;
          *(float *)((long)puVar17 + 0x44) = fVar75 + fVar77;
          *(float *)(puVar17 + 9) = fVar76 + fVar78;
          *(float *)(puVar17 + 0xc) = fVar35 + fVar77;
          *(float *)((long)puVar17 + 100) = fVar43 + fVar78;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[1];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 9);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 10);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          *(uint *)(puVar17 + 1) = uVar29;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x24);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x25);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x26);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            *(uint *)((long)puVar17 + 0x24) = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[7];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x39);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x3a);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            *(uint *)(puVar17 + 8) = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x4c);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x4d);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x4e);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
            *(undefined4 *)((long)puVar17 + 0x24) = 0xffffffff;
            *(undefined4 *)(puVar17 + 8) = 0xffffffff;
          }
          *(uint *)((long)puVar17 + 0x5c) = uVar29;
          FUN_004e4558(param_1);
          break;
        case 0xe1:
          if ((*param_1 & 3) == 2) {
            *(ushort *)(puVar8 + 0x1c) = (ushort)param_1[1] & 0x200;
            *(ushort *)(puVar8 + 0x1e) = (ushort)param_1[1] & 0x400;
            uVar24 = param_1[1];
            uVar23 = (uint)uVar24;
            puVar8[0x31] = 0;
            *(short *)(puVar8 + 4) = (short)(uVar23 & 0x9ff);
            *(uint *)puVar8 = uVar23 >> 7 & 3;
            uVar29 = uVar23 >> 2 & 0x200 | ((uVar23 & 0x9ff) >> 4 & 1) << 8;
            *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
            *(ushort *)(puVar8 + 0x24) = (ushort)((uVar23 & 0xffff) >> 5) & 3;
            *(short *)(puVar8 + 8) = (short)uVar29;
            *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | (ushort)uVar24 & 0xf;
            uVar29 = *(uint *)((long)param_1 + 0xc) >> 0xc;
            *(ushort *)(puVar8 + 0x14) = (ushort)uVar29 & 0xf8;
            uVar23 = *(uint *)((long)param_1 + 0xc) >> 7;
            *(ushort *)(puVar8 + 0x12) = (ushort)uVar23 & 0xf8;
            uVar30 = -(*(uint *)((long)param_1 + 0xc) >> 2 & 0x3ffffff8);
            *(ushort *)(puVar8 + 0x18) = (ushort)uVar30 & 0xf8;
            uVar4 = (uint)*(ushort *)((long)param_1 + 0xc) * -8;
            *(ushort *)(puVar8 + 0x16) = (ushort)uVar4 & 0xf8;
            if (((uVar30 | uVar23 | uVar29 | uVar4) & 0xf8) != 0) goto LAB_004dde84;
LAB_004dea00:
            plVar18 = (long *)(*(long **)puVar9);
            puVar8[0x1a] = 0;
            goto LAB_004dea08;
          }
          uVar24 = param_1[1];
          uVar23 = (uint)uVar24;
          puVar8[0x31] = 0;
          *(short *)(puVar8 + 4) = (short)(uVar23 & 0x9ff);
          *(uint *)puVar8 = uVar23 >> 7 & 3;
          uVar29 = uVar23 >> 2 & 0x200 | ((uVar23 & 0x9ff) >> 4 & 1) << 8;
          *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
          *(ushort *)(puVar8 + 0x24) = (ushort)((uVar23 & 0xffff) >> 5) & 3;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | (ushort)uVar24 & 0xf;
          break;
        case 0xe2:
          uVar29 = (uint)param_1[1];
          uVar23 = -(uVar29 >> 2 & 0x3ffffff8);
          *(ushort *)(puVar8 + 0x12) = (ushort)(uVar29 >> 7) & 0xf8;
          *(ushort *)(puVar8 + 0x14) = (ushort)(uVar29 >> 0xc) & 0xf8;
          *(ushort *)(puVar8 + 0x16) = (ushort)(uVar29 * -8) & 0xf8;
          *(ushort *)(puVar8 + 0x18) = (ushort)uVar23 & 0xf8;
          if (((uVar29 >> 7 | uVar29 >> 0xc | uVar29 * -8 | uVar23) & 0xf8) == 0) goto LAB_004dea00;
LAB_004dde84:
          plVar18 = (long *)(*(long **)puVar9);
          puVar8[0x1a] = 1;
          pcVar25 = (code *)(*(void **)(*plVar18 + 0x98));
LAB_004dde98:
          lift_fcall((unsigned long)((unsigned long)pcVar25), plVar18,1);
          break;
        case 0xe6:
        case 0xf1:
          break;
        case 0xf0:
          FUN_004e51fc((long)(param_1));
          break;
        case 0xf2:
          iVar21 = *(int *)((long)param_1 + 0xc);
          uVar29 = *(uint *)lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8);
          *(undefined4 *)lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8) = 0xffffffff;
          *(undefined **)puVar6 = puVar10 + (ulong)(iVar21 != 0) * 0x18;
          xpLibgpu_BuffersSet(uVar29);
          break;
        case 0xf3:
          local_9e = (undefined2)*(undefined4 *)((long)param_1 + 0xc);
          local_a0 = (undefined2)((uint)*(undefined4 *)((long)param_1 + 0xc) >> 0x10);
          local_9a = (undefined2)param_1[2];
          local_9c = (undefined2)(param_1[2] >> 0x10);
          XpPs1VRam_moveImage((PS1_RECT *)&local_a0,(uint)*(ushort *)((long)param_1 + 0x14),
                     (uint)(ushort)param_1[3]);
          break;
        case 0xf4:
          if ((void *)param_1[2] != (void *)0x0) {
            lift_fcall((unsigned long)(param_1[2]), param_1[3]);
          }
          plVar18 = (long *)(*(long **)puVar9);
LAB_004dea08:
          pcVar25 = (code *)(*(void **)(*plVar18 + 0x98));
          goto LAB_004dea38;
        case 0xf5:
          if ((0 < (int)*(uint *)((long)param_1 + 0xc)) &&
             ((*(uint *)((long)param_1 + 0xc) & 1) != 0)) {
            plVar18 = (long *)(*(long **)puVar9);
            puVar8[0x31] = 0;
            pcVar25 = (code *)(*(void **)(*plVar18 + 0x90));
            goto LAB_004dde98;
          }
          plVar18 = (long *)(*(long **)puVar9);
          puVar8[0x31] = 1;
          pcVar25 = (code *)(*(void **)(*plVar18 + 0x90));
LAB_004dea38:
          lift_fcall((unsigned long)((unsigned long)pcVar25), plVar18,0);
          break;
        case 0xf7:
          uVar36 = 1;
          if (*(int *)((long)param_1 + 0xc) != 0) {
            uVar36 = 2;
          }
          *(undefined4 *)(puVar8 + 0x28) = uVar36;
        }
switchD_004dd904_caseD_e6:
        param_1 = (ulong *)(*param_1 & 0xfffffffffffffffc);
      } while (param_1 != (ulong *)0x0);
      break;
    case 2:
      do {
        if ((*param_1 & 3) == 0) goto switchD_004df684_caseD_e6;
        bVar63 = *(byte *)((long)param_1 + 0xb);
        uVar23 = (uint)(char)bVar63;
        uVar29 = uVar23;
        if (-1 < (char)bVar63) {
          uVar29 = (int)(char)bVar63 & 0xfffffffc;
          if (puVar8[0x21] != '\0') {
            uVar23 = uVar23 | 2;
            *(byte *)((long)param_1 + 0xb) = (byte)uVar23;
          }
          puVar8[0x20] = (byte)(uVar23 >> 1) & 1;
          puVar8[0x22] = *(byte *)((long)param_1 + 0xb) & 1;
        }
        puVar7 = (decltype(puVar7))lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8);
        switch(uVar29 & 0xff) {
        case 0x10:
          FUN_004e57a4((long)(param_1));
          break;
        default:
          if ((*param_1 & 3) != 0) goto LAB_004e33b0;
          break;
        case 0x14:
          FUN_004e5f6c((undefined8 *)(param_1));
          break;
        case 0x1c:
          FUN_004e52d8((undefined8 *)(param_1));
          break;
        case 0x20:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x24);
          sVar46 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar52 = *(short *)((long)param_1 + 0x12);
          sVar31 = *(short *)((long)param_1 + 0x14);
          sVar38 = *(short *)((long)param_1 + 0x16);
          *pfVar20 = fVar75 * (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[1] = fVar76 * (float)(int)sVar46;
          pfVar20[3] = fVar75 * (float)(int)(short)uVar24;
          pfVar20[4] = fVar76 * (float)(int)sVar52;
          pfVar20[6] = fVar75 * (float)(int)sVar31;
          pfVar20[7] = fVar76 * (float)(int)sVar38;
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          goto LAB_004e118c;
        case 0x24:
          puVar19 = (undefined4 *)xpLibgpu_GetGuMemory(0x3c);
          uVar3 = *(ushort *)((long)param_1 + 0x1a);
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = uVar3 >> 5 & 3;
          *(uint *)puVar8 = uVar3 >> 7 & 3;
          *(ushort *)(puVar8 + 6) = (uVar3 & 0xf) << 6;
          uVar29 = uVar3 >> 2 & 0x200 | (uVar3 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar3 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          sVar46 = *(short *)((long)param_1 + 0x14);
          sVar52 = *(short *)((long)param_1 + 0x16);
          sVar39 = *(short *)((long)param_1 + 0x1c);
          sVar47 = *(short *)((long)param_1 + 0x1e);
          uVar50 = (decltype(uVar50))NEON_ucvtf((uint)(byte)param_1[2]);
          uVar56 = (decltype(uVar56))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          uVar34 = (decltype(uVar34))NEON_ucvtf((uint)(byte)param_1[3]);
          uVar42 = (decltype(uVar42))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x19));
          uVar36 = (decltype(uVar36))NEON_ucvtf((uint)(byte)param_1[4]);
          uVar44 = (decltype(uVar44))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x21));
          *puVar19 = uVar50;
          puVar19[1] = uVar56;
          puVar19[5] = uVar34;
          puVar19[6] = uVar42;
          puVar19[10] = uVar36;
          puVar19[0xb] = uVar44;
          puVar19[2] = fVar75 * (float)(int)sVar31;
          puVar19[3] = fVar76 * (float)(int)sVar38;
          puVar19[7] = fVar75 * (float)(int)sVar46;
          puVar19[8] = fVar76 * (float)(int)sVar52;
          puVar19[0xc] = fVar75 * (float)(int)sVar39;
          puVar19[0xd] = fVar76 * (float)(int)sVar47;
          FUN_004e33f0((long)(param_1), (void *)(puVar19));
          break;
        case 0x28:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x30);
          sVar52 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar39 = *(short *)((long)param_1 + 0x12);
          sVar31 = *(short *)((long)param_1 + 0x14);
          sVar38 = *(short *)((long)param_1 + 0x16);
          uVar26 = param_1[3];
          sVar46 = *(short *)((long)param_1 + 0x1a);
          *pfVar20 = fVar75 * (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[1] = fVar76 * (float)(int)sVar52;
          pfVar20[3] = fVar75 * (float)(int)(short)uVar24;
          pfVar20[4] = fVar76 * (float)(int)sVar39;
          pfVar20[6] = fVar75 * (float)(int)sVar31;
          pfVar20[7] = fVar76 * (float)(int)sVar38;
          pfVar20[9] = fVar75 * (float)(int)(short)uVar26;
          pfVar20[10] = fVar76 * (float)(int)sVar46;
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          iVar14 = 4;
          iVar22 = 4;
          goto LAB_004e1190;
        case 0x2c:
          puVar19 = (undefined4 *)xpLibgpu_GetGuMemory(0x50);
          uVar3 = *(ushort *)((long)param_1 + 0x1a);
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = uVar3 >> 5 & 3;
          *(uint *)puVar8 = uVar3 >> 7 & 3;
          *(ushort *)(puVar8 + 6) = (uVar3 & 0xf) << 6;
          uVar29 = uVar3 >> 2 & 0x200 | (uVar3 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar3 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          sVar46 = *(short *)((long)param_1 + 0x14);
          sVar52 = *(short *)((long)param_1 + 0x16);
          sVar39 = *(short *)((long)param_1 + 0x1c);
          sVar47 = *(short *)((long)param_1 + 0x1e);
          sVar53 = *(short *)((long)param_1 + 0x24);
          sVar79 = *(short *)((long)param_1 + 0x26);
          uVar34 = (decltype(uVar34))NEON_ucvtf((uint)(byte)param_1[2]);
          uVar42 = (decltype(uVar42))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          uVar49 = (decltype(uVar49))NEON_ucvtf((uint)(byte)param_1[3]);
          uVar55 = (decltype(uVar55))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x19));
          uVar36 = (decltype(uVar36))NEON_ucvtf((uint)(byte)param_1[4]);
          uVar44 = (decltype(uVar44))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x21));
          uVar50 = (decltype(uVar50))NEON_ucvtf((uint)(byte)param_1[5]);
          uVar56 = (decltype(uVar56))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x29));
          *puVar19 = uVar34;
          puVar19[1] = uVar42;
          puVar19[5] = uVar49;
          puVar19[6] = uVar55;
          puVar19[10] = uVar36;
          puVar19[0xb] = uVar44;
          puVar19[0xf] = uVar50;
          puVar19[0x10] = uVar56;
          puVar19[2] = fVar75 * (float)(int)sVar31;
          puVar19[3] = fVar76 * (float)(int)sVar38;
          puVar19[7] = fVar75 * (float)(int)sVar46;
          puVar19[8] = fVar76 * (float)(int)sVar52;
          puVar19[0xc] = fVar75 * (float)(int)sVar39;
          puVar19[0xd] = fVar76 * (float)(int)sVar47;
          puVar19[0x11] = fVar75 * (float)(int)sVar53;
          puVar19[0x12] = fVar76 * (float)(int)sVar79;
          FUN_004e381c((long)(param_1), (void *)(puVar19));
          break;
        case 0x30:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x30);
          sVar46 = *(short *)((long)param_1 + 0xe);
          sVar52 = *(short *)((long)param_1 + 0x14);
          sVar39 = *(short *)((long)param_1 + 0x16);
          sVar31 = *(short *)((long)param_1 + 0x1c);
          sVar38 = *(short *)((long)param_1 + 0x1e);
          pfVar20[1] = fVar75 * (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[2] = fVar76 * (float)(int)sVar46;
          pfVar20[5] = fVar75 * (float)(int)sVar52;
          pfVar20[6] = fVar76 * (float)(int)sVar39;
          pfVar20[9] = fVar75 * (float)(int)sVar31;
          pfVar20[10] = fVar76 * (float)(int)sVar38;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          *pfVar20 = fVar77;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          pfVar20[4] = fVar77;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[3] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          pfVar20[8] = fVar77;
          uVar61 = *(undefined2 *)(puVar8 + 0x24);
          bVar63 = 0xff;
          goto LAB_004e117c;
        case 0x34:
          puVar19 = (undefined4 *)xpLibgpu_GetGuMemory(0x54);
          uVar3 = *(ushort *)((long)param_1 + 0x1e);
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = uVar3 >> 5 & 3;
          *(uint *)puVar8 = uVar3 >> 7 & 3;
          *(ushort *)(puVar8 + 6) = (uVar3 & 0xf) << 6;
          uVar29 = uVar3 >> 2 & 0x200 | (uVar3 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar3 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[3];
          sVar46 = *(short *)((long)param_1 + 0x1a);
          sVar52 = *(short *)((long)param_1 + 0x24);
          sVar39 = *(short *)((long)param_1 + 0x26);
          uVar50 = (decltype(uVar50))NEON_ucvtf((uint)(byte)param_1[2]);
          uVar56 = (decltype(uVar56))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          uVar34 = (decltype(uVar34))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x1c));
          uVar42 = (decltype(uVar42))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x1d));
          uVar36 = (decltype(uVar36))NEON_ucvtf((uint)(byte)param_1[5]);
          uVar44 = (decltype(uVar44))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x29));
          *puVar19 = uVar50;
          puVar19[1] = uVar56;
          puVar19[7] = uVar34;
          puVar19[8] = uVar42;
          puVar19[3] = fVar75 * (float)(int)sVar31;
          puVar19[4] = fVar76 * (float)(int)sVar38;
          puVar19[10] = fVar75 * (float)(int)(short)uVar24;
          puVar19[0xb] = fVar76 * (float)(int)sVar46;
          puVar19[0x11] = fVar75 * (float)(int)sVar52;
          puVar19[0x12] = fVar76 * (float)(int)sVar39;
          puVar19[0xe] = uVar36;
          puVar19[0xf] = uVar44;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[1];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 9);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 10);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          puVar19[2] = uVar29;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x14);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x15);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x16);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            puVar19[9] = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[4];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x21);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x22);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
            puVar19[9] = 0xffffffff;
          }
          puVar19[0x10] = uVar29;
          FUN_004e3690(param_1);
          break;
        case 0x38:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x40);
          sVar39 = *(short *)((long)param_1 + 0xe);
          sVar47 = *(short *)((long)param_1 + 0x14);
          sVar53 = *(short *)((long)param_1 + 0x16);
          sVar31 = *(short *)((long)param_1 + 0x1c);
          sVar38 = *(short *)((long)param_1 + 0x1e);
          sVar46 = *(short *)((long)param_1 + 0x24);
          sVar52 = *(short *)((long)param_1 + 0x26);
          pfVar20[1] = fVar75 * (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[2] = fVar76 * (float)(int)sVar39;
          pfVar20[5] = fVar75 * (float)(int)sVar47;
          pfVar20[6] = fVar76 * (float)(int)sVar53;
          pfVar20[9] = fVar75 * (float)(int)sVar31;
          pfVar20[10] = fVar76 * (float)(int)sVar38;
          pfVar20[0xd] = fVar75 * (float)(int)sVar46;
          pfVar20[0xe] = fVar76 * (float)(int)sVar52;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          *pfVar20 = fVar77;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          pfVar20[4] = fVar77;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[3] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          pfVar20[8] = fVar77;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[4] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          pfVar20[0xc] = fVar77;
          uVar61 = *(undefined2 *)(puVar8 + 0x24);
          bVar63 = 0xff;
          goto LAB_004df600;
        case 0x3c:
          puVar19 = (undefined4 *)xpLibgpu_GetGuMemory(0x70);
          uVar3 = *(ushort *)((long)param_1 + 0x1e);
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = uVar3 >> 5 & 3;
          *(uint *)puVar8 = uVar3 >> 7 & 3;
          *(ushort *)(puVar8 + 6) = (uVar3 & 0xf) << 6;
          uVar29 = uVar3 >> 2 & 0x200 | (uVar3 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar3 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[3];
          sVar46 = *(short *)((long)param_1 + 0x1a);
          sVar52 = *(short *)((long)param_1 + 0x24);
          sVar39 = *(short *)((long)param_1 + 0x26);
          uVar26 = param_1[6];
          sVar47 = *(short *)((long)param_1 + 0x32);
          uVar34 = (decltype(uVar34))NEON_ucvtf((uint)(byte)param_1[2]);
          uVar42 = (decltype(uVar42))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          uVar49 = (decltype(uVar49))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x1c));
          uVar55 = (decltype(uVar55))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x1d));
          uVar36 = (decltype(uVar36))NEON_ucvtf((uint)(byte)param_1[5]);
          uVar44 = (decltype(uVar44))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x29));
          uVar50 = (decltype(uVar50))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x34));
          uVar56 = (decltype(uVar56))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x35));
          *puVar19 = uVar34;
          puVar19[1] = uVar42;
          puVar19[7] = uVar49;
          puVar19[8] = uVar55;
          puVar19[0xe] = uVar36;
          puVar19[0xf] = uVar44;
          puVar19[0x15] = uVar50;
          puVar19[0x16] = uVar56;
          puVar19[3] = fVar75 * (float)(int)sVar31;
          puVar19[4] = fVar76 * (float)(int)sVar38;
          puVar19[10] = fVar75 * (float)(int)(short)uVar24;
          puVar19[0xb] = fVar76 * (float)(int)sVar46;
          puVar19[0x11] = fVar75 * (float)(int)sVar52;
          puVar19[0x12] = fVar76 * (float)(int)sVar39;
          puVar19[0x18] = fVar75 * (float)(int)(short)uVar26;
          puVar19[0x19] = fVar76 * (float)(int)sVar47;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[1];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 9);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 10);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          puVar19[2] = uVar29;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x14);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x15);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x16);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            puVar19[9] = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[4];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x21);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x22);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            puVar19[0x10] = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x2c);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x2d);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x2e);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
            puVar19[9] = 0xffffffff;
            puVar19[0x10] = 0xffffffff;
          }
          puVar19[0x17] = uVar29;
          FUN_004e3aec(param_1);
          break;
        case 0x40:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x18);
          sVar31 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar38 = *(short *)((long)param_1 + 0x12);
          *pfVar20 = fVar75 * (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[1] = fVar76 * (float)(int)sVar31;
          pfVar20[3] = fVar75 * (float)(int)(short)uVar24;
          pfVar20[4] = fVar76 * (float)(int)sVar38;
          if (puVar8[0x22] == '\0') {
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)param_1[1]);
            *(undefined4 *)(puVar8 + 0x2c) = 0;
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          uVar29 = (decltype(uVar29))lift_load(&DAT_00bf600c, 0, 8);
          lift_icall((void *)(**(long **)puVar9 + 0x30), *(long **)puVar9,puVar8);
          puVar17 = (undefined8 *)lift_icall((void *)(**(long **)puVar9 + 0x38), *(long **)puVar9);
          puVar7 = (decltype(puVar7))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
          fVar78 = lift_f32lo(*(undefined8 *)pfVar20);
          fVar77 = lift_f32hi((uint64_t)(*(undefined8 *)pfVar20));
          uVar73 = **(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
          *(char *)(puVar17 + 1) = (char)uVar29;
          uVar59 = (undefined1)(uVar29 >> 8);
          *(undefined1 *)((long)puVar17 + 9) = uVar59;
          uVar60 = (undefined1)(uVar29 >> 0x10);
          *(undefined1 *)((long)puVar17 + 10) = uVar60;
          uVar73 = (decltype(uVar73))NEON_ucvtf(uVar73,4);
          uVar62 = (undefined1)(uVar29 >> 0x18);
          *(undefined1 *)((long)puVar17 + 0xb) = uVar62;
          *puVar17 = CONCAT44((fVar77 + fVar77) / lift_f32hi((uint64_t)(uVar73)) + fVar74,
                              (fVar78 + fVar78) / lift_f32lo((uint64_t)(uVar73)) + fVar72);
          uVar73 = **(undefined8 **)puVar7;
          fVar78 = lift_f32lo(*(undefined8 *)(pfVar20 + 3));
          fVar77 = lift_f32hi((uint64_t)(*(undefined8 *)(pfVar20 + 3)));
          *(char *)((long)puVar17 + 0x1c) = (char)uVar29;
          *(undefined1 *)((long)puVar17 + 0x1d) = uVar59;
          uVar73 = (decltype(uVar73))NEON_ucvtf(uVar73,4);
          *(undefined1 *)((long)puVar17 + 0x1e) = uVar60;
          *(ulong *)((long)puVar17 + 0x14) =
               CONCAT44((fVar77 + fVar77) / lift_f32hi((uint64_t)(uVar73)) + fVar74,
                        (fVar78 + fVar78) / lift_f32lo((uint64_t)(uVar73)) + fVar72);
          *(undefined1 *)((long)puVar17 + 0x1f) = uVar62;
          lift_icall((void *)(**(long **)puVar9 + 0x48), *(long **)puVar9,3,2);
          param_4 = (void *)0x1;
          glColorMask(1,1,1);
          glGetError();
          break;
        case 0x48:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x24);
          sVar46 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar52 = *(short *)((long)param_1 + 0x12);
          sVar31 = *(short *)((long)param_1 + 0x14);
          sVar38 = *(short *)((long)param_1 + 0x16);
          *pfVar20 = fVar75 * (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[1] = fVar76 * (float)(int)sVar46;
          pfVar20[3] = fVar75 * (float)(int)(short)uVar24;
          pfVar20[4] = fVar76 * (float)(int)sVar52;
          pfVar20[6] = fVar75 * (float)(int)sVar31;
          pfVar20[7] = fVar76 * (float)(int)sVar38;
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          iVar14 = 2;
          iVar22 = 3;
          goto LAB_004df614;
        case 0x4c:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x30);
          sVar52 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar39 = *(short *)((long)param_1 + 0x12);
          sVar31 = *(short *)((long)param_1 + 0x14);
          sVar38 = *(short *)((long)param_1 + 0x16);
          uVar26 = param_1[3];
          sVar46 = *(short *)((long)param_1 + 0x1a);
          *pfVar20 = fVar75 * (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[1] = fVar76 * (float)(int)sVar52;
          pfVar20[3] = fVar75 * (float)(int)(short)uVar24;
          pfVar20[4] = fVar76 * (float)(int)sVar39;
          pfVar20[6] = fVar75 * (float)(int)sVar31;
          pfVar20[7] = fVar76 * (float)(int)sVar38;
          pfVar20[9] = fVar75 * (float)(int)(short)uVar26;
          pfVar20[10] = fVar76 * (float)(int)sVar46;
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          iVar14 = 2;
          goto LAB_004df610;
        case 0x50:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x20);
          sVar31 = *(short *)((long)param_1 + 0xe);
          sVar38 = *(short *)((long)param_1 + 0x14);
          sVar46 = *(short *)((long)param_1 + 0x16);
          pfVar20[1] = fVar75 * (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[2] = fVar76 * (float)(int)sVar31;
          pfVar20[5] = fVar75 * (float)(int)sVar38;
          pfVar20[6] = fVar76 * (float)(int)sVar46;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          *pfVar20 = fVar77;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          pfVar20[4] = fVar77;
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar14 = 1;
          iVar21 = 0x80011c;
          iVar22 = 2;
          goto LAB_004df614;
        case 0x58:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x30);
          sVar46 = *(short *)((long)param_1 + 0xe);
          sVar52 = *(short *)((long)param_1 + 0x14);
          sVar39 = *(short *)((long)param_1 + 0x16);
          sVar31 = *(short *)((long)param_1 + 0x1c);
          sVar38 = *(short *)((long)param_1 + 0x1e);
          pfVar20[1] = fVar75 * (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[2] = fVar76 * (float)(int)sVar46;
          pfVar20[5] = fVar75 * (float)(int)sVar52;
          pfVar20[6] = fVar76 * (float)(int)sVar39;
          pfVar20[9] = fVar75 * (float)(int)sVar31;
          pfVar20[10] = fVar76 * (float)(int)sVar38;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          *pfVar20 = fVar77;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          pfVar20[4] = fVar77;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[3] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          pfVar20[8] = fVar77;
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar14 = 2;
          iVar21 = 0x80011c;
          iVar22 = 3;
          goto LAB_004df614;
        case 0x5c:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x40);
          sVar39 = *(short *)((long)param_1 + 0xe);
          sVar47 = *(short *)((long)param_1 + 0x14);
          sVar53 = *(short *)((long)param_1 + 0x16);
          sVar31 = *(short *)((long)param_1 + 0x1c);
          sVar38 = *(short *)((long)param_1 + 0x1e);
          sVar46 = *(short *)((long)param_1 + 0x24);
          sVar52 = *(short *)((long)param_1 + 0x26);
          pfVar20[1] = fVar75 * (float)(int)*(short *)((long)param_1 + 0xc);
          pfVar20[2] = fVar76 * (float)(int)sVar39;
          pfVar20[5] = fVar75 * (float)(int)sVar47;
          pfVar20[6] = fVar76 * (float)(int)sVar53;
          pfVar20[9] = fVar75 * (float)(int)sVar31;
          pfVar20[10] = fVar76 * (float)(int)sVar38;
          pfVar20[0xd] = fVar75 * (float)(int)sVar46;
          pfVar20[0xe] = fVar76 * (float)(int)sVar52;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          *pfVar20 = fVar77;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          pfVar20[4] = fVar77;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[3] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          pfVar20[8] = fVar77;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[4] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          pfVar20[0xc] = fVar77;
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar14 = 2;
          goto LAB_004df608;
        case 0x60:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x18);
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar46 = *(short *)((long)param_1 + 0x12);
          *pfVar20 = fVar75 * (float)(int)sVar31;
          pfVar20[1] = fVar76 * (float)(int)sVar38;
          pfVar20[3] = fVar75 * ((float)(int)sVar31 + (float)(int)(short)uVar24);
          pfVar20[4] = fVar76 * ((float)(int)sVar38 + (float)(int)sVar46);
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          iVar14 = 6;
          iVar22 = 2;
          goto LAB_004df614;
        case 100:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x28);
          sVar46 = *(short *)((long)param_1 + 0x14);
          sVar52 = *(short *)((long)param_1 + 0x16);
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          fVar77 = (float)NEON_ucvtf((uint)(byte)param_1[2]);
          fVar78 = (float)NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          *pfVar20 = fVar77;
          pfVar20[1] = fVar78;
          pfVar20[2] = fVar75 * (float)(int)sVar31;
          pfVar20[3] = fVar76 * (float)(int)sVar38;
          pfVar20[7] = fVar75 * ((float)(int)sVar46 + (float)(int)sVar31);
          pfVar20[8] = fVar76 * ((float)(int)sVar52 + (float)(int)sVar38);
          pfVar20[5] = fVar77 + (float)(int)sVar46;
          pfVar20[6] = fVar78 + (float)(int)sVar52;
          FUN_004e3c78((long)(param_1), (void *)(pfVar20));
          break;
        case 0x68:
          puVar17 = (undefined8 *)xpLibgpu_GetGuMemory(0x50);
          uVar23 = (uint)param_1[2];
          uVar3 = (ushort)param_1[2];
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = (ushort)(uVar23 >> 5) & 3;
          *(uint *)puVar8 = uVar23 >> 7 & 3;
          *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
          uVar29 = uVar23 >> 2 & 0x200 | (uVar23 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar23 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          fVar33 = *(float *)((long)param_1 + 0x14);
          fVar41 = *(float *)(param_1 + 3);
          fVar32 = *(float *)((long)param_1 + 0x24);
          fVar40 = *(float *)(param_1 + 5);
          fVar77 = *(float *)((long)param_1 + 0x34);
          fVar78 = *(float *)(param_1 + 7);
          fVar35 = *(float *)((long)param_1 + 0x44);
          fVar43 = *(float *)(param_1 + 9);
          uVar73 = *(undefined8 *)((long)param_1 + 0x2c);
          uVar27 = *(undefined8 *)((long)param_1 + 0x3c);
          uVar28 = *(undefined8 *)((long)param_1 + 0x4c);
          *puVar17 = (undefined8)(*(undefined8 *)((long)param_1 + 0x1c));
          *(undefined8 *)((long)puVar17 + 0x14) = uVar73;
          puVar17[5] = (undefined8)(uVar27);
          *(undefined8 *)((long)puVar17 + 0x3c) = uVar28;
          *(float *)(puVar17 + 1) = fVar75 * fVar33;
          *(float *)((long)puVar17 + 0xc) = fVar76 * fVar41;
          *(float *)((long)puVar17 + 0x1c) = fVar75 * fVar32;
          *(float *)(puVar17 + 4) = fVar76 * fVar40;
          *(float *)(puVar17 + 6) = fVar75 * fVar77;
          *(float *)((long)puVar17 + 0x34) = fVar76 * fVar78;
          *(float *)((long)puVar17 + 0x44) = fVar75 * fVar35;
          *(float *)(puVar17 + 9) = fVar76 * fVar43;
          FUN_004e4b58((long)(param_1), (undefined8 *)(puVar17));
          break;
        case 0x6c:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x28);
          fVar32 = *(float *)(param_1 + 3);
          fVar40 = *(float *)((long)param_1 + 0x1c);
          fVar35 = *(float *)(param_1 + 4);
          fVar41 = *(float *)((long)param_1 + 0x24);
          fVar77 = *(float *)(param_1 + 2);
          uVar59 = (decltype(uVar59))SUB41(fVar77,0);
          uVar60 = (undefined1)((uint)fVar77 >> 8);
          uVar61 = (undefined2)((uint)fVar77 >> 0x10);
          fVar78 = *(float *)((long)param_1 + 0x14);
          uVar62 = (decltype(uVar62))SUB41(fVar78,0);
          uVar64 = (undefined1)((uint)fVar78 >> 8);
          uVar65 = (undefined2)((uint)fVar78 >> 0x10);
          fVar33 = fVar35 + fVar77;
          uVar69 = (decltype(uVar69))SUB41(fVar33,0);
          uVar70 = (undefined1)((uint)fVar33 >> 8);
          uVar71 = (undefined2)((uint)fVar33 >> 0x10);
          fVar43 = fVar41 + fVar78;
          uVar66 = (decltype(uVar66))SUB41(fVar43,0);
          uVar67 = (undefined1)((uint)fVar43 >> 8);
          uVar68 = (undefined2)((uint)fVar43 >> 0x10);
          if ((*(byte *)((long)param_1 + 0xc) >> 5 & 1) == 0) {
            fVar77 = fVar75 * fVar77;
            uVar59 = (decltype(uVar59))SUB41(fVar77,0);
            uVar60 = (undefined1)((uint)fVar77 >> 8);
            uVar61 = (undefined2)((uint)fVar77 >> 0x10);
            fVar33 = fVar75 * fVar33;
            uVar69 = (decltype(uVar69))SUB41(fVar33,0);
            uVar70 = (undefined1)((uint)fVar33 >> 8);
            uVar71 = (undefined2)((uint)fVar33 >> 0x10);
            fVar78 = fVar76 * fVar78;
            uVar62 = (decltype(uVar62))SUB41(fVar78,0);
            uVar64 = (undefined1)((uint)fVar78 >> 8);
            uVar65 = (undefined2)((uint)fVar78 >> 0x10);
            fVar43 = fVar76 * fVar43;
            uVar66 = (decltype(uVar66))SUB41(fVar43,0);
            uVar67 = (undefined1)((uint)fVar43 >> 8);
            uVar68 = (undefined2)((uint)fVar43 >> 0x10);
          }
          pfVar20[2] = (float)CONCAT22(uVar61,CONCAT11(uVar60,uVar59));
          pfVar20[3] = (float)CONCAT22(uVar65,CONCAT11(uVar64,uVar62));
          pfVar20[7] = (float)CONCAT22(uVar71,CONCAT11(uVar70,uVar69));
          pfVar20[8] = (float)CONCAT22(uVar68,CONCAT11(uVar67,uVar66));
          *pfVar20 = fVar32;
          pfVar20[1] = fVar40;
          pfVar20[5] = fVar32 + fVar35;
          pfVar20[6] = fVar40 + fVar41;
          FUN_004e3ef4(param_1);
          break;
        case 0x70:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x30);
          fVar35 = *(float *)((long)param_1 + 0xc);
          fVar43 = *(float *)(param_1 + 2);
          fVar33 = *(float *)(param_1 + 3);
          fVar41 = *(float *)((long)param_1 + 0x1c);
          fVar78 = *(float *)((long)param_1 + 0x24);
          uVar62 = (decltype(uVar62))SUB41(fVar78,0);
          uVar64 = (undefined1)((uint)fVar78 >> 8);
          uVar65 = (undefined2)((uint)fVar78 >> 0x10);
          fVar77 = *(float *)(param_1 + 5);
          uVar59 = (decltype(uVar59))SUB41(fVar77,0);
          uVar60 = (undefined1)((uint)fVar77 >> 8);
          uVar61 = (undefined2)((uint)fVar77 >> 0x10);
          if ((*(byte *)((long)param_1 + 0x23) >> 5 & 1) == 0) {
            fVar35 = fVar75 * fVar35;
            fVar33 = fVar75 * fVar33;
            fVar78 = fVar75 * fVar78;
            uVar62 = (decltype(uVar62))SUB41(fVar78,0);
            uVar64 = (undefined1)((uint)fVar78 >> 8);
            uVar65 = (undefined2)((uint)fVar78 >> 0x10);
            fVar43 = fVar76 * fVar43;
            fVar41 = fVar76 * fVar41;
            fVar77 = fVar76 * fVar77;
            uVar59 = (decltype(uVar59))SUB41(fVar77,0);
            uVar60 = (undefined1)((uint)fVar77 >> 8);
            uVar61 = (undefined2)((uint)fVar77 >> 0x10);
          }
          pfVar20[1] = fVar35;
          pfVar20[2] = fVar43;
          pfVar20[5] = fVar33;
          pfVar20[6] = fVar41;
          pfVar20[9] = (float)CONCAT22(uVar65,CONCAT11(uVar64,uVar62));
          pfVar20[10] = (float)CONCAT22(uVar61,CONCAT11(uVar60,uVar59));
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          *pfVar20 = fVar77;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)(*(uint3 *)((long)param_1 + 0x14) | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          pfVar20[4] = fVar77;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[4] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          pfVar20[8] = fVar77;
          uVar61 = *(undefined2 *)(puVar8 + 0x24);
          bVar63 = *(byte *)((long)param_1 + 0x17);
LAB_004e117c:
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(uVar61), (uint)(bVar63));
          iVar21 = 0x80011c;
LAB_004e118c:
          iVar14 = 3;
          iVar22 = 3;
LAB_004e1190:
          subGuMDrawArray(iVar14,iVar21,iVar22,param_4,pfVar20);
          break;
        case 0x74:
          puVar17 = (undefined8 *)xpLibgpu_GetGuMemory(0x54);
          uVar23 = (uint)param_1[2];
          uVar3 = (ushort)param_1[2];
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = (ushort)(uVar23 >> 5) & 3;
          *(uint *)puVar8 = uVar23 >> 7 & 3;
          *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
          uVar29 = uVar23 >> 2 & 0x200 | (uVar23 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar23 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          uVar27 = *(undefined8 *)((long)param_1 + 0x1c);
          uVar24 = param_1[6];
          uVar73 = *(undefined8 *)((long)param_1 + 0x44);
          fVar41 = *(float *)((long)param_1 + 0x14);
          fVar33 = *(float *)(param_1 + 3);
          fVar43 = *(float *)(param_1 + 5);
          fVar35 = *(float *)((long)param_1 + 0x2c);
          fVar78 = *(float *)((long)param_1 + 0x3c);
          uVar62 = (decltype(uVar62))SUB41(fVar78,0);
          uVar64 = (undefined1)((uint)fVar78 >> 8);
          uVar65 = (undefined2)((uint)fVar78 >> 0x10);
          fVar77 = *(float *)(param_1 + 8);
          uVar59 = (decltype(uVar59))SUB41(fVar77,0);
          uVar60 = (undefined1)((uint)fVar77 >> 8);
          uVar61 = (undefined2)((uint)fVar77 >> 0x10);
          if ((*(byte *)((long)param_1 + 0xc) >> 5 & 1) == 0) {
            fVar41 = fVar75 * fVar41;
            fVar43 = fVar75 * fVar43;
            fVar78 = fVar75 * fVar78;
            uVar62 = (decltype(uVar62))SUB41(fVar78,0);
            uVar64 = (undefined1)((uint)fVar78 >> 8);
            uVar65 = (undefined2)((uint)fVar78 >> 0x10);
            fVar33 = fVar76 * fVar33;
            fVar35 = fVar76 * fVar35;
            fVar77 = fVar76 * fVar77;
            uVar59 = (decltype(uVar59))SUB41(fVar77,0);
            uVar60 = (undefined1)((uint)fVar77 >> 8);
            uVar61 = (undefined2)((uint)fVar77 >> 0x10);
          }
          *(float *)((long)puVar17 + 0xc) = fVar41;
          *(float *)(puVar17 + 2) = fVar33;
          *(float *)(puVar17 + 5) = fVar43;
          *(float *)((long)puVar17 + 0x2c) = fVar35;
          *(uint *)((long)puVar17 + 0x44) = CONCAT22(uVar65,CONCAT11(uVar64,uVar62));
          *(uint *)(puVar17 + 9) = CONCAT22(uVar61,CONCAT11(uVar60,uVar59));
          *puVar17 = (undefined8)(uVar27);
          *(ulong *)((long)puVar17 + 0x1c) = uVar24;
          puVar17[7] = (undefined8)(uVar73);
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[1];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 9);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 10);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          *(uint *)(puVar17 + 1) = uVar29;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x24);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x25);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x26);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            *(uint *)((long)puVar17 + 0x24) = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[7];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x39);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x3a);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
            *(undefined4 *)((long)puVar17 + 0x24) = 0xffffffff;
          }
          *(uint *)(puVar17 + 8) = uVar29;
          FUN_004e4170(param_1);
          break;
        case 0x78:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x40);
          fVar33 = *(float *)((long)param_1 + 0xc);
          fVar41 = *(float *)(param_1 + 2);
          fVar32 = *(float *)(param_1 + 3);
          fVar40 = *(float *)((long)param_1 + 0x1c);
          fVar77 = *(float *)((long)param_1 + 0x24);
          uVar59 = (decltype(uVar59))SUB41(fVar77,0);
          uVar60 = (undefined1)((uint)fVar77 >> 8);
          uVar61 = (undefined2)((uint)fVar77 >> 0x10);
          fVar78 = *(float *)(param_1 + 5);
          uVar62 = (decltype(uVar62))SUB41(fVar78,0);
          uVar64 = (undefined1)((uint)fVar78 >> 8);
          uVar65 = (undefined2)((uint)fVar78 >> 0x10);
          fVar43 = *(float *)(param_1 + 6);
          uVar69 = (decltype(uVar69))SUB41(fVar43,0);
          uVar70 = (undefined1)((uint)fVar43 >> 8);
          uVar71 = (undefined2)((uint)fVar43 >> 0x10);
          fVar35 = *(float *)((long)param_1 + 0x34);
          uVar66 = (decltype(uVar66))SUB41(fVar35,0);
          uVar67 = (undefined1)((uint)fVar35 >> 8);
          uVar68 = (undefined2)((uint)fVar35 >> 0x10);
          if ((*(byte *)((long)param_1 + 0x23) >> 5 & 1) == 0) {
            fVar33 = fVar75 * fVar33;
            fVar32 = fVar75 * fVar32;
            fVar77 = fVar75 * fVar77;
            uVar59 = (decltype(uVar59))SUB41(fVar77,0);
            uVar60 = (undefined1)((uint)fVar77 >> 8);
            uVar61 = (undefined2)((uint)fVar77 >> 0x10);
            fVar43 = fVar75 * fVar43;
            uVar69 = (decltype(uVar69))SUB41(fVar43,0);
            uVar70 = (undefined1)((uint)fVar43 >> 8);
            uVar71 = (undefined2)((uint)fVar43 >> 0x10);
            fVar41 = fVar76 * fVar41;
            fVar40 = fVar76 * fVar40;
            fVar78 = fVar76 * fVar78;
            uVar62 = (decltype(uVar62))SUB41(fVar78,0);
            uVar64 = (undefined1)((uint)fVar78 >> 8);
            uVar65 = (undefined2)((uint)fVar78 >> 0x10);
            fVar35 = fVar76 * fVar35;
            uVar66 = (decltype(uVar66))SUB41(fVar35,0);
            uVar67 = (undefined1)((uint)fVar35 >> 8);
            uVar68 = (undefined2)((uint)fVar35 >> 0x10);
          }
          pfVar20[1] = fVar33;
          pfVar20[2] = fVar41;
          pfVar20[5] = fVar32;
          pfVar20[6] = fVar40;
          pfVar20[9] = (float)CONCAT22(uVar61,CONCAT11(uVar60,uVar59));
          pfVar20[10] = (float)CONCAT22(uVar65,CONCAT11(uVar64,uVar62));
          pfVar20[0xd] = (float)CONCAT22(uVar71,CONCAT11(uVar70,uVar69));
          pfVar20[0xe] = (float)CONCAT22(uVar68,CONCAT11(uVar67,uVar66));
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          *pfVar20 = fVar77;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)(*(uint3 *)((long)param_1 + 0x14) | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          pfVar20[4] = fVar77;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)((uint3)param_1[4] | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          pfVar20[8] = fVar77;
          if (puVar8[0x22] == '\0') {
            fVar77 = (float)(*(uint3 *)((long)param_1 + 0x2c) | 0xff000000);
          }
          else {
            fVar77 = -NAN;
          }
          pfVar20[0xc] = fVar77;
          uVar61 = *(undefined2 *)(puVar8 + 0x24);
          bVar63 = *(byte *)((long)param_1 + 0x17);
LAB_004df600:
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(uVar61), (uint)(bVar63));
          iVar14 = 4;
LAB_004df608:
          iVar21 = 0x80011c;
LAB_004df610:
          iVar22 = 4;
LAB_004df614:
          subGuDrawArray(iVar14,iVar21,iVar22,param_4,pfVar20);
          break;
        case 0x7c:
          puVar17 = (undefined8 *)xpLibgpu_GetGuMemory(0x70);
          uVar23 = (uint)param_1[2];
          uVar3 = (ushort)param_1[2];
          *(ushort *)(puVar8 + 4) = uVar3;
          *(uint *)puVar8 = uVar23 >> 7 & 3;
          uVar29 = uVar23 >> 2 & 0x200 | (uVar23 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar23 & 0x3000) != 0;
          *(ushort *)(puVar8 + 0x24) = (ushort)(uVar23 >> 5) & 3;
          *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          uVar26 = param_1[6];
          uVar73 = *(undefined8 *)((long)param_1 + 0x44);
          uVar24 = param_1[0xb];
          fVar78 = *(float *)((long)param_1 + 0x14);
          uVar62 = (decltype(uVar62))SUB41(fVar78,0);
          uVar64 = (undefined1)((uint)fVar78 >> 8);
          uVar65 = (undefined2)((uint)fVar78 >> 0x10);
          fVar77 = *(float *)(param_1 + 3);
          uVar59 = (decltype(uVar59))SUB41(fVar77,0);
          uVar60 = (undefined1)((uint)fVar77 >> 8);
          uVar61 = (undefined2)((uint)fVar77 >> 0x10);
          fVar40 = *(float *)(param_1 + 5);
          fVar32 = *(float *)((long)param_1 + 0x2c);
          fVar33 = *(float *)((long)param_1 + 0x3c);
          fVar41 = *(float *)(param_1 + 8);
          fVar43 = *(float *)(param_1 + 10);
          uVar69 = (decltype(uVar69))SUB41(fVar43,0);
          uVar70 = (undefined1)((uint)fVar43 >> 8);
          uVar71 = (undefined2)((uint)fVar43 >> 0x10);
          fVar35 = *(float *)((long)param_1 + 0x54);
          uVar66 = (decltype(uVar66))SUB41(fVar35,0);
          uVar67 = (undefined1)((uint)fVar35 >> 8);
          uVar68 = (undefined2)((uint)fVar35 >> 0x10);
          if ((*(byte *)((long)param_1 + 0xc) >> 5 & 1) == 0) {
            fVar78 = fVar75 * fVar78;
            uVar62 = (decltype(uVar62))SUB41(fVar78,0);
            uVar64 = (undefined1)((uint)fVar78 >> 8);
            uVar65 = (undefined2)((uint)fVar78 >> 0x10);
            fVar40 = fVar75 * fVar40;
            fVar33 = fVar75 * fVar33;
            fVar43 = fVar75 * fVar43;
            uVar69 = (decltype(uVar69))SUB41(fVar43,0);
            uVar70 = (undefined1)((uint)fVar43 >> 8);
            uVar71 = (undefined2)((uint)fVar43 >> 0x10);
            fVar77 = fVar76 * fVar77;
            uVar59 = (decltype(uVar59))SUB41(fVar77,0);
            uVar60 = (undefined1)((uint)fVar77 >> 8);
            uVar61 = (undefined2)((uint)fVar77 >> 0x10);
            fVar32 = fVar76 * fVar32;
            fVar41 = fVar76 * fVar41;
            fVar35 = fVar76 * fVar35;
            uVar66 = (decltype(uVar66))SUB41(fVar35,0);
            uVar67 = (undefined1)((uint)fVar35 >> 8);
            uVar68 = (undefined2)((uint)fVar35 >> 0x10);
          }
          *puVar17 = (undefined8)(*(undefined8 *)((long)param_1 + 0x1c));
          *(ulong *)((long)puVar17 + 0x1c) = uVar26;
          puVar17[7] = (undefined8)(uVar73);
          *(ulong *)((long)puVar17 + 0x54) = uVar24;
          *(uint *)((long)puVar17 + 0xc) = CONCAT22(uVar65,CONCAT11(uVar64,uVar62));
          *(uint *)(puVar17 + 2) = CONCAT22(uVar61,CONCAT11(uVar60,uVar59));
          *(float *)(puVar17 + 5) = fVar40;
          *(float *)((long)puVar17 + 0x2c) = fVar32;
          *(float *)((long)puVar17 + 0x44) = fVar33;
          *(float *)(puVar17 + 9) = fVar41;
          *(uint *)(puVar17 + 0xc) = CONCAT22(uVar71,CONCAT11(uVar70,uVar69));
          *(uint *)((long)puVar17 + 100) = CONCAT22(uVar68,CONCAT11(uVar67,uVar66));
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[1];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 9);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 10);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          *(uint *)(puVar17 + 1) = uVar29;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x24);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x25);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x26);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            *(uint *)((long)puVar17 + 0x24) = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[7];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x39);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x3a);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            *(uint *)(puVar17 + 8) = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x4c);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x4d);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x4e);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
            *(undefined4 *)((long)puVar17 + 0x24) = 0xffffffff;
            *(undefined4 *)(puVar17 + 8) = 0xffffffff;
          }
          *(uint *)((long)puVar17 + 0x5c) = uVar29;
          FUN_004e4558(param_1);
          break;
        case 0xe1:
          if ((*param_1 & 3) == 2) {
            *(ushort *)(puVar8 + 0x1c) = (ushort)param_1[1] & 0x200;
            *(ushort *)(puVar8 + 0x1e) = (ushort)param_1[1] & 0x400;
            uVar24 = param_1[1];
            uVar23 = (uint)uVar24;
            puVar8[0x31] = 0;
            *(short *)(puVar8 + 4) = (short)(uVar23 & 0x9ff);
            *(uint *)puVar8 = uVar23 >> 7 & 3;
            uVar29 = uVar23 >> 2 & 0x200 | ((uVar23 & 0x9ff) >> 4 & 1) << 8;
            *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
            *(ushort *)(puVar8 + 0x24) = (ushort)((uVar23 & 0xffff) >> 5) & 3;
            *(short *)(puVar8 + 8) = (short)uVar29;
            *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | (ushort)uVar24 & 0xf;
            uVar29 = *(uint *)((long)param_1 + 0xc) >> 0xc;
            *(ushort *)(puVar8 + 0x14) = (ushort)uVar29 & 0xf8;
            uVar23 = *(uint *)((long)param_1 + 0xc) >> 7;
            *(ushort *)(puVar8 + 0x12) = (ushort)uVar23 & 0xf8;
            uVar30 = -(*(uint *)((long)param_1 + 0xc) >> 2 & 0x3ffffff8);
            *(ushort *)(puVar8 + 0x18) = (ushort)uVar30 & 0xf8;
            uVar4 = (uint)*(ushort *)((long)param_1 + 0xc) * -8;
            *(ushort *)(puVar8 + 0x16) = (ushort)uVar4 & 0xf8;
            if (((uVar30 | uVar23 | uVar29 | uVar4) & 0xf8) != 0) goto LAB_004e06b4;
LAB_004e07ac:
            plVar18 = (long *)(*(long **)puVar9);
            puVar8[0x1a] = 0;
            pcVar25 = (code *)(*(void **)(*plVar18 + 0x98));
            goto LAB_004e0814;
          }
          uVar24 = param_1[1];
          uVar23 = (uint)uVar24;
          puVar8[0x31] = 0;
          *(short *)(puVar8 + 4) = (short)(uVar23 & 0x9ff);
          *(uint *)puVar8 = uVar23 >> 7 & 3;
          uVar29 = uVar23 >> 2 & 0x200 | ((uVar23 & 0x9ff) >> 4 & 1) << 8;
          *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
          *(ushort *)(puVar8 + 0x24) = (ushort)((uVar23 & 0xffff) >> 5) & 3;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | (ushort)uVar24 & 0xf;
          break;
        case 0xe2:
          uVar29 = (uint)param_1[1];
          uVar23 = -(uVar29 >> 2 & 0x3ffffff8);
          *(ushort *)(puVar8 + 0x12) = (ushort)(uVar29 >> 7) & 0xf8;
          *(ushort *)(puVar8 + 0x14) = (ushort)(uVar29 >> 0xc) & 0xf8;
          *(ushort *)(puVar8 + 0x16) = (ushort)(uVar29 * -8) & 0xf8;
          *(ushort *)(puVar8 + 0x18) = (ushort)uVar23 & 0xf8;
          if (((uVar29 >> 7 | uVar29 >> 0xc | uVar29 * -8 | uVar23) & 0xf8) == 0) goto LAB_004e07ac;
LAB_004e06b4:
          plVar18 = (long *)(*(long **)puVar9);
          puVar8[0x1a] = 1;
          pcVar25 = (code *)(*(void **)(*plVar18 + 0x98));
LAB_004e06c8:
          lift_fcall((unsigned long)((unsigned long)pcVar25), plVar18,1);
          break;
        case 0xe6:
          break;
        case 0xf0:
          FUN_004e51fc((long)(param_1));
          break;
        case 0xf1:
          fVar75 = *(float *)((long)param_1 + 0xc) * *(float *)(puVar6 + 8);
          fVar76 = *(float *)((long)param_1 + 0xc) * *(float *)puVar6;
          break;
        case 0xf2:
          iVar21 = *(int *)((long)param_1 + 0xc);
          uVar29 = *(uint *)lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8);
          *(undefined4 *)lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8) = 0xffffffff;
          *(undefined **)puVar7 = puVar10 + (ulong)(iVar21 != 0) * 0x18;
          xpLibgpu_BuffersSet(uVar29);
          break;
        case 0xf3:
          local_9e = (undefined2)*(undefined4 *)((long)param_1 + 0xc);
          local_a0 = (undefined2)((uint)*(undefined4 *)((long)param_1 + 0xc) >> 0x10);
          local_9a = (undefined2)param_1[2];
          local_9c = (undefined2)(param_1[2] >> 0x10);
          XpPs1VRam_moveImage((PS1_RECT *)&local_a0,(uint)*(ushort *)((long)param_1 + 0x14),
                     (uint)(ushort)param_1[3]);
          break;
        case 0xf4:
          if ((void *)param_1[2] != (void *)0x0) {
            lift_fcall((unsigned long)(param_1[2]), param_1[3]);
          }
          lift_icall((void *)(**(long **)puVar9 + 0x98), *(long **)puVar9,0);
          fVar75 = *(float *)(puVar6 + 8);
          fVar76 = *(float *)puVar6;
          break;
        case 0xf5:
          if ((0 < (int)*(uint *)((long)param_1 + 0xc)) &&
             ((*(uint *)((long)param_1 + 0xc) & 1) != 0)) {
            plVar18 = (long *)(*(long **)puVar9);
            puVar8[0x31] = 0;
            pcVar25 = (code *)(*(void **)(*plVar18 + 0x90));
            goto LAB_004e06c8;
          }
          plVar18 = (long *)(*(long **)puVar9);
          puVar8[0x31] = 1;
          pcVar25 = (code *)(*(void **)(*plVar18 + 0x90));
LAB_004e0814:
          lift_fcall((unsigned long)((unsigned long)pcVar25), plVar18,0);
          break;
        case 0xf7:
          uVar36 = 1;
          if (*(int *)((long)param_1 + 0xc) != 0) {
            uVar36 = 2;
          }
          *(undefined4 *)(puVar8 + 0x28) = uVar36;
        }
switchD_004df684_caseD_e6:
        param_1 = (ulong *)(*param_1 & 0xfffffffffffffffc);
      } while (param_1 != (ulong *)0x0);
      break;
    case 3:
      do {
        if ((*param_1 & 3) == 0) goto switchD_004e145c_caseD_e6;
        bVar63 = *(byte *)((long)param_1 + 0xb);
        uVar23 = (uint)(char)bVar63;
        uVar29 = uVar23;
        if (-1 < (char)bVar63) {
          uVar29 = (int)(char)bVar63 & 0xfffffffc;
          if (puVar8[0x21] != '\0') {
            uVar23 = uVar23 | 2;
            *(byte *)((long)param_1 + 0xb) = (byte)uVar23;
          }
          puVar8[0x20] = (byte)(uVar23 >> 1) & 1;
          puVar8[0x22] = *(byte *)((long)param_1 + 0xb) & 1;
        }
        puVar7 = (decltype(puVar7))lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8);
        switch(uVar29 & 0xff) {
        case 0x10:
          FUN_004e57a4((long)(param_1));
          break;
        default:
          if ((*param_1 & 3) != 0) goto LAB_004e33b0;
          break;
        case 0x14:
          FUN_004e5f6c((undefined8 *)(param_1));
          break;
        case 0x1c:
          FUN_004e52d8((undefined8 *)(param_1));
          break;
        case 0x20:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x24);
          sVar46 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar52 = *(short *)((long)param_1 + 0x12);
          sVar31 = *(short *)((long)param_1 + 0x14);
          sVar38 = *(short *)((long)param_1 + 0x16);
          *pfVar20 = fVar75 * (fVar77 + (float)(int)*(short *)((long)param_1 + 0xc));
          pfVar20[1] = fVar76 * (fVar78 + (float)(int)sVar46);
          pfVar20[3] = fVar75 * (fVar77 + (float)(int)(short)uVar24);
          pfVar20[4] = fVar76 * (fVar78 + (float)(int)sVar52);
          pfVar20[6] = fVar75 * (fVar77 + (float)(int)sVar31);
          pfVar20[7] = fVar76 * (fVar78 + (float)(int)sVar38);
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          goto LAB_004e3194;
        case 0x24:
          puVar19 = (undefined4 *)xpLibgpu_GetGuMemory(0x3c);
          uVar3 = *(ushort *)((long)param_1 + 0x1a);
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = uVar3 >> 5 & 3;
          *(uint *)puVar8 = uVar3 >> 7 & 3;
          *(ushort *)(puVar8 + 6) = (uVar3 & 0xf) << 6;
          uVar29 = uVar3 >> 2 & 0x200 | (uVar3 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar3 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          sVar46 = *(short *)((long)param_1 + 0x14);
          sVar52 = *(short *)((long)param_1 + 0x16);
          sVar39 = *(short *)((long)param_1 + 0x1c);
          sVar47 = *(short *)((long)param_1 + 0x1e);
          uVar50 = (decltype(uVar50))NEON_ucvtf((uint)(byte)param_1[2]);
          uVar56 = (decltype(uVar56))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          uVar34 = (decltype(uVar34))NEON_ucvtf((uint)(byte)param_1[3]);
          uVar42 = (decltype(uVar42))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x19));
          uVar36 = (decltype(uVar36))NEON_ucvtf((uint)(byte)param_1[4]);
          uVar44 = (decltype(uVar44))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x21));
          *puVar19 = uVar50;
          puVar19[1] = uVar56;
          puVar19[5] = uVar34;
          puVar19[6] = uVar42;
          puVar19[10] = uVar36;
          puVar19[0xb] = uVar44;
          puVar19[2] = fVar75 * (fVar77 + (float)(int)sVar31);
          puVar19[3] = fVar76 * (fVar78 + (float)(int)sVar38);
          puVar19[7] = fVar75 * (fVar77 + (float)(int)sVar46);
          puVar19[8] = fVar76 * (fVar78 + (float)(int)sVar52);
          puVar19[0xc] = fVar75 * (fVar77 + (float)(int)sVar39);
          puVar19[0xd] = fVar76 * (fVar78 + (float)(int)sVar47);
          FUN_004e33f0((long)(param_1), (void *)(puVar19));
          break;
        case 0x28:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x30);
          sVar52 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar39 = *(short *)((long)param_1 + 0x12);
          sVar31 = *(short *)((long)param_1 + 0x14);
          sVar38 = *(short *)((long)param_1 + 0x16);
          uVar26 = param_1[3];
          sVar46 = *(short *)((long)param_1 + 0x1a);
          *pfVar20 = fVar75 * (fVar77 + (float)(int)*(short *)((long)param_1 + 0xc));
          pfVar20[1] = fVar76 * (fVar78 + (float)(int)sVar52);
          pfVar20[3] = fVar75 * (fVar77 + (float)(int)(short)uVar24);
          pfVar20[4] = fVar76 * (fVar78 + (float)(int)sVar39);
          pfVar20[6] = fVar75 * (fVar77 + (float)(int)sVar31);
          pfVar20[7] = fVar76 * (fVar78 + (float)(int)sVar38);
          pfVar20[9] = fVar75 * (fVar77 + (float)(int)(short)uVar26);
          pfVar20[10] = fVar76 * (fVar78 + (float)(int)sVar46);
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          iVar14 = 4;
          iVar22 = 4;
          goto LAB_004e3198;
        case 0x2c:
          puVar19 = (undefined4 *)xpLibgpu_GetGuMemory(0x50);
          uVar3 = *(ushort *)((long)param_1 + 0x1a);
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = uVar3 >> 5 & 3;
          *(uint *)puVar8 = uVar3 >> 7 & 3;
          *(ushort *)(puVar8 + 6) = (uVar3 & 0xf) << 6;
          uVar29 = uVar3 >> 2 & 0x200 | (uVar3 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar3 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          sVar46 = *(short *)((long)param_1 + 0x14);
          sVar52 = *(short *)((long)param_1 + 0x16);
          sVar39 = *(short *)((long)param_1 + 0x1c);
          sVar47 = *(short *)((long)param_1 + 0x1e);
          sVar53 = *(short *)((long)param_1 + 0x24);
          sVar79 = *(short *)((long)param_1 + 0x26);
          uVar34 = (decltype(uVar34))NEON_ucvtf((uint)(byte)param_1[2]);
          uVar42 = (decltype(uVar42))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          uVar49 = (decltype(uVar49))NEON_ucvtf((uint)(byte)param_1[3]);
          uVar55 = (decltype(uVar55))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x19));
          uVar36 = (decltype(uVar36))NEON_ucvtf((uint)(byte)param_1[4]);
          uVar44 = (decltype(uVar44))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x21));
          uVar50 = (decltype(uVar50))NEON_ucvtf((uint)(byte)param_1[5]);
          uVar56 = (decltype(uVar56))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x29));
          *puVar19 = uVar34;
          puVar19[1] = uVar42;
          puVar19[5] = uVar49;
          puVar19[6] = uVar55;
          puVar19[10] = uVar36;
          puVar19[0xb] = uVar44;
          puVar19[0xf] = uVar50;
          puVar19[0x10] = uVar56;
          puVar19[2] = fVar75 * (fVar77 + (float)(int)sVar31);
          puVar19[3] = fVar76 * (fVar78 + (float)(int)sVar38);
          puVar19[7] = fVar75 * (fVar77 + (float)(int)sVar46);
          puVar19[8] = fVar76 * (fVar78 + (float)(int)sVar52);
          puVar19[0xc] = fVar75 * (fVar77 + (float)(int)sVar39);
          puVar19[0xd] = fVar76 * (fVar78 + (float)(int)sVar47);
          puVar19[0x11] = fVar75 * (fVar77 + (float)(int)sVar53);
          puVar19[0x12] = fVar76 * (fVar78 + (float)(int)sVar79);
          FUN_004e381c((long)(param_1), (void *)(puVar19));
          break;
        case 0x30:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x30);
          sVar46 = *(short *)((long)param_1 + 0xe);
          sVar52 = *(short *)((long)param_1 + 0x14);
          sVar39 = *(short *)((long)param_1 + 0x16);
          sVar31 = *(short *)((long)param_1 + 0x1c);
          sVar38 = *(short *)((long)param_1 + 0x1e);
          pfVar20[1] = fVar75 * (fVar77 + (float)(int)*(short *)((long)param_1 + 0xc));
          pfVar20[2] = fVar76 * (fVar78 + (float)(int)sVar46);
          pfVar20[5] = fVar75 * (fVar77 + (float)(int)sVar52);
          pfVar20[6] = fVar76 * (fVar78 + (float)(int)sVar39);
          pfVar20[9] = fVar75 * (fVar77 + (float)(int)sVar31);
          pfVar20[10] = fVar76 * (fVar78 + (float)(int)sVar38);
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          *pfVar20 = fVar35;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          pfVar20[4] = fVar35;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[3] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          pfVar20[8] = fVar35;
          uVar61 = *(undefined2 *)(puVar8 + 0x24);
          bVar63 = 0xff;
          goto LAB_004e3184;
        case 0x34:
          puVar19 = (undefined4 *)xpLibgpu_GetGuMemory(0x54);
          uVar3 = *(ushort *)((long)param_1 + 0x1e);
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = uVar3 >> 5 & 3;
          *(uint *)puVar8 = uVar3 >> 7 & 3;
          *(ushort *)(puVar8 + 6) = (uVar3 & 0xf) << 6;
          uVar29 = uVar3 >> 2 & 0x200 | (uVar3 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar3 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[3];
          sVar46 = *(short *)((long)param_1 + 0x1a);
          sVar52 = *(short *)((long)param_1 + 0x24);
          sVar39 = *(short *)((long)param_1 + 0x26);
          uVar26 = param_1[5];
          bVar63 = *(byte *)((long)param_1 + 0x29);
          uVar36 = (decltype(uVar36))NEON_ucvtf((uint)(byte)param_1[2]);
          uVar44 = (decltype(uVar44))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          uVar50 = (decltype(uVar50))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x1c));
          uVar56 = (decltype(uVar56))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x1d));
          *puVar19 = uVar36;
          puVar19[1] = uVar44;
          puVar19[7] = uVar50;
          puVar19[8] = uVar56;
          uVar36 = (decltype(uVar36))NEON_ucvtf((uint)(byte)uVar26);
          uVar44 = (decltype(uVar44))NEON_ucvtf((uint)bVar63);
          puVar19[3] = fVar75 * (fVar77 + (float)(int)sVar31);
          puVar19[4] = fVar76 * (fVar78 + (float)(int)sVar38);
          puVar19[10] = fVar75 * (fVar77 + (float)(int)(short)uVar24);
          puVar19[0xb] = fVar76 * (fVar78 + (float)(int)sVar46);
          puVar19[0x11] = fVar75 * (fVar77 + (float)(int)sVar52);
          puVar19[0x12] = fVar76 * (fVar78 + (float)(int)sVar39);
          puVar19[0xe] = uVar36;
          puVar19[0xf] = uVar44;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[1];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 9);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 10);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          puVar19[2] = uVar29;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x14);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x15);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x16);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            puVar19[9] = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[4];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x21);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x22);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
            puVar19[9] = 0xffffffff;
          }
          puVar19[0x10] = uVar29;
          FUN_004e3690(param_1);
          break;
        case 0x38:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x40);
          sVar39 = *(short *)((long)param_1 + 0xe);
          sVar47 = *(short *)((long)param_1 + 0x14);
          sVar53 = *(short *)((long)param_1 + 0x16);
          sVar31 = *(short *)((long)param_1 + 0x1c);
          sVar38 = *(short *)((long)param_1 + 0x1e);
          sVar46 = *(short *)((long)param_1 + 0x24);
          sVar52 = *(short *)((long)param_1 + 0x26);
          pfVar20[1] = fVar75 * (fVar77 + (float)(int)*(short *)((long)param_1 + 0xc));
          pfVar20[2] = fVar76 * (fVar78 + (float)(int)sVar39);
          pfVar20[5] = fVar75 * (fVar77 + (float)(int)sVar47);
          pfVar20[6] = fVar76 * (fVar78 + (float)(int)sVar53);
          pfVar20[9] = fVar75 * (fVar77 + (float)(int)sVar31);
          pfVar20[10] = fVar76 * (fVar78 + (float)(int)sVar38);
          pfVar20[0xd] = fVar75 * (fVar77 + (float)(int)sVar46);
          pfVar20[0xe] = fVar76 * (fVar78 + (float)(int)sVar52);
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          *pfVar20 = fVar35;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          pfVar20[4] = fVar35;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[3] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          pfVar20[8] = fVar35;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[4] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          pfVar20[0xc] = fVar35;
          uVar61 = *(undefined2 *)(puVar8 + 0x24);
          bVar63 = 0xff;
          goto LAB_004e13d8;
        case 0x3c:
          puVar19 = (undefined4 *)xpLibgpu_GetGuMemory(0x70);
          uVar3 = *(ushort *)((long)param_1 + 0x1e);
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = uVar3 >> 5 & 3;
          *(uint *)puVar8 = uVar3 >> 7 & 3;
          *(ushort *)(puVar8 + 6) = (uVar3 & 0xf) << 6;
          uVar29 = uVar3 >> 2 & 0x200 | (uVar3 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar3 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[3];
          sVar46 = *(short *)((long)param_1 + 0x1a);
          sVar52 = *(short *)((long)param_1 + 0x24);
          sVar39 = *(short *)((long)param_1 + 0x26);
          uVar26 = param_1[6];
          sVar47 = *(short *)((long)param_1 + 0x32);
          uVar34 = (decltype(uVar34))NEON_ucvtf((uint)(byte)param_1[2]);
          uVar42 = (decltype(uVar42))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          uVar49 = (decltype(uVar49))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x1c));
          uVar55 = (decltype(uVar55))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x1d));
          uVar36 = (decltype(uVar36))NEON_ucvtf((uint)(byte)param_1[5]);
          uVar44 = (decltype(uVar44))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x29));
          uVar50 = (decltype(uVar50))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x34));
          uVar56 = (decltype(uVar56))NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x35));
          *puVar19 = uVar34;
          puVar19[1] = uVar42;
          puVar19[7] = uVar49;
          puVar19[8] = uVar55;
          puVar19[0xe] = uVar36;
          puVar19[0xf] = uVar44;
          puVar19[0x15] = uVar50;
          puVar19[0x16] = uVar56;
          puVar19[3] = fVar75 * (fVar77 + (float)(int)sVar31);
          puVar19[4] = fVar76 * (fVar78 + (float)(int)sVar38);
          puVar19[10] = fVar75 * (fVar77 + (float)(int)(short)uVar24);
          puVar19[0xb] = fVar76 * (fVar78 + (float)(int)sVar46);
          puVar19[0x11] = fVar75 * (fVar77 + (float)(int)sVar52);
          puVar19[0x12] = fVar76 * (fVar78 + (float)(int)sVar39);
          puVar19[0x18] = fVar75 * (fVar77 + (float)(int)(short)uVar26);
          puVar19[0x19] = fVar76 * (fVar78 + (float)(int)sVar47);
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[1];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 9);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 10);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          puVar19[2] = uVar29;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x14);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x15);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x16);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            puVar19[9] = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[4];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x21);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x22);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            puVar19[0x10] = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x2c);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x2d);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x2e);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
            puVar19[9] = 0xffffffff;
            puVar19[0x10] = 0xffffffff;
          }
          puVar19[0x17] = uVar29;
          FUN_004e3aec(param_1);
          break;
        case 0x40:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x18);
          sVar31 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar38 = *(short *)((long)param_1 + 0x12);
          *pfVar20 = fVar75 * (fVar77 + (float)(int)*(short *)((long)param_1 + 0xc));
          pfVar20[1] = fVar76 * (fVar78 + (float)(int)sVar31);
          pfVar20[3] = fVar75 * (fVar77 + (float)(int)(short)uVar24);
          pfVar20[4] = fVar76 * (fVar78 + (float)(int)sVar38);
          if (puVar8[0x22] == '\0') {
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)param_1[1]);
            *(undefined4 *)(puVar8 + 0x2c) = 0;
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          uVar29 = (decltype(uVar29))lift_load(&DAT_00bf600c, 0, 8);
          lift_icall((void *)(**(long **)puVar9 + 0x30), *(long **)puVar9,puVar8);
          puVar17 = (undefined8 *)lift_icall((void *)(**(long **)puVar9 + 0x38), *(long **)puVar9);
          puVar7 = (decltype(puVar7))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
          fVar43 = lift_f32lo(*(undefined8 *)pfVar20);
          fVar35 = lift_f32hi((uint64_t)(*(undefined8 *)pfVar20));
          uVar73 = **(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
          *(char *)(puVar17 + 1) = (char)uVar29;
          uVar59 = (undefined1)(uVar29 >> 8);
          *(undefined1 *)((long)puVar17 + 9) = uVar59;
          uVar60 = (undefined1)(uVar29 >> 0x10);
          *(undefined1 *)((long)puVar17 + 10) = uVar60;
          uVar73 = (decltype(uVar73))NEON_ucvtf(uVar73,4);
          uVar62 = (undefined1)(uVar29 >> 0x18);
          *(undefined1 *)((long)puVar17 + 0xb) = uVar62;
          *puVar17 = CONCAT44((fVar35 + fVar35) / lift_f32hi((uint64_t)(uVar73)) + fVar74,
                              (fVar43 + fVar43) / lift_f32lo((uint64_t)(uVar73)) + fVar72);
          uVar73 = **(undefined8 **)puVar7;
          fVar43 = lift_f32lo(*(undefined8 *)(pfVar20 + 3));
          fVar35 = lift_f32hi((uint64_t)(*(undefined8 *)(pfVar20 + 3)));
          *(char *)((long)puVar17 + 0x1c) = (char)uVar29;
          *(undefined1 *)((long)puVar17 + 0x1d) = uVar59;
          uVar73 = (decltype(uVar73))NEON_ucvtf(uVar73,4);
          *(undefined1 *)((long)puVar17 + 0x1e) = uVar60;
          *(ulong *)((long)puVar17 + 0x14) =
               CONCAT44((fVar35 + fVar35) / lift_f32hi((uint64_t)(uVar73)) + fVar74,
                        (fVar43 + fVar43) / lift_f32lo((uint64_t)(uVar73)) + fVar72);
          *(undefined1 *)((long)puVar17 + 0x1f) = uVar62;
          lift_icall((void *)(**(long **)puVar9 + 0x48), *(long **)puVar9,3,2);
          param_4 = (void *)0x1;
          glColorMask(1,1,1);
          glGetError();
          break;
        case 0x48:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x24);
          sVar46 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar52 = *(short *)((long)param_1 + 0x12);
          sVar31 = *(short *)((long)param_1 + 0x14);
          sVar38 = *(short *)((long)param_1 + 0x16);
          *pfVar20 = fVar75 * (fVar77 + (float)(int)*(short *)((long)param_1 + 0xc));
          pfVar20[1] = fVar76 * (fVar78 + (float)(int)sVar46);
          pfVar20[3] = fVar75 * (fVar77 + (float)(int)(short)uVar24);
          pfVar20[4] = fVar76 * (fVar78 + (float)(int)sVar52);
          pfVar20[6] = fVar75 * (fVar77 + (float)(int)sVar31);
          pfVar20[7] = fVar76 * (fVar78 + (float)(int)sVar38);
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          iVar14 = 2;
          iVar22 = 3;
          goto LAB_004e13ec;
        case 0x4c:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x30);
          sVar52 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar39 = *(short *)((long)param_1 + 0x12);
          sVar31 = *(short *)((long)param_1 + 0x14);
          sVar38 = *(short *)((long)param_1 + 0x16);
          uVar26 = param_1[3];
          sVar46 = *(short *)((long)param_1 + 0x1a);
          *pfVar20 = fVar75 * (fVar77 + (float)(int)*(short *)((long)param_1 + 0xc));
          pfVar20[1] = fVar76 * (fVar78 + (float)(int)sVar52);
          pfVar20[3] = fVar75 * (fVar77 + (float)(int)(short)uVar24);
          pfVar20[4] = fVar76 * (fVar78 + (float)(int)sVar39);
          pfVar20[6] = fVar75 * (fVar77 + (float)(int)sVar31);
          pfVar20[7] = fVar76 * (fVar78 + (float)(int)sVar38);
          pfVar20[9] = fVar75 * (fVar77 + (float)(int)(short)uVar26);
          pfVar20[10] = fVar76 * (fVar78 + (float)(int)sVar46);
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          iVar14 = 2;
          goto LAB_004e13e8;
        case 0x50:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x20);
          sVar31 = *(short *)((long)param_1 + 0xe);
          sVar38 = *(short *)((long)param_1 + 0x14);
          sVar46 = *(short *)((long)param_1 + 0x16);
          pfVar20[1] = fVar75 * (fVar77 + (float)(int)*(short *)((long)param_1 + 0xc));
          pfVar20[2] = fVar76 * (fVar78 + (float)(int)sVar31);
          pfVar20[5] = fVar75 * (fVar77 + (float)(int)sVar38);
          pfVar20[6] = fVar76 * (fVar78 + (float)(int)sVar46);
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          *pfVar20 = fVar35;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          pfVar20[4] = fVar35;
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar14 = 1;
          iVar21 = 0x80011c;
          iVar22 = 2;
          goto LAB_004e13ec;
        case 0x58:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x30);
          sVar46 = *(short *)((long)param_1 + 0xe);
          sVar52 = *(short *)((long)param_1 + 0x14);
          sVar39 = *(short *)((long)param_1 + 0x16);
          sVar31 = *(short *)((long)param_1 + 0x1c);
          sVar38 = *(short *)((long)param_1 + 0x1e);
          pfVar20[1] = fVar75 * (fVar77 + (float)(int)*(short *)((long)param_1 + 0xc));
          pfVar20[2] = fVar76 * (fVar78 + (float)(int)sVar46);
          pfVar20[5] = fVar75 * (fVar77 + (float)(int)sVar52);
          pfVar20[6] = fVar76 * (fVar78 + (float)(int)sVar39);
          pfVar20[9] = fVar75 * (fVar77 + (float)(int)sVar31);
          pfVar20[10] = fVar76 * (fVar78 + (float)(int)sVar38);
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          *pfVar20 = fVar35;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          pfVar20[4] = fVar35;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[3] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          pfVar20[8] = fVar35;
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar14 = 2;
          iVar21 = 0x80011c;
          iVar22 = 3;
          goto LAB_004e13ec;
        case 0x5c:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x40);
          sVar39 = *(short *)((long)param_1 + 0xe);
          sVar47 = *(short *)((long)param_1 + 0x14);
          sVar53 = *(short *)((long)param_1 + 0x16);
          sVar31 = *(short *)((long)param_1 + 0x1c);
          sVar38 = *(short *)((long)param_1 + 0x1e);
          sVar46 = *(short *)((long)param_1 + 0x24);
          sVar52 = *(short *)((long)param_1 + 0x26);
          pfVar20[1] = fVar75 * (fVar77 + (float)(int)*(short *)((long)param_1 + 0xc));
          pfVar20[2] = fVar76 * (fVar78 + (float)(int)sVar39);
          pfVar20[5] = fVar75 * (fVar77 + (float)(int)sVar47);
          pfVar20[6] = fVar76 * (fVar78 + (float)(int)sVar53);
          pfVar20[9] = fVar75 * (fVar77 + (float)(int)sVar31);
          pfVar20[10] = fVar76 * (fVar78 + (float)(int)sVar38);
          pfVar20[0xd] = fVar75 * (fVar77 + (float)(int)sVar46);
          pfVar20[0xe] = fVar76 * (fVar78 + (float)(int)sVar52);
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          *pfVar20 = fVar35;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[2] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          pfVar20[4] = fVar35;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[3] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          pfVar20[8] = fVar35;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[4] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          pfVar20[0xc] = fVar35;
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar14 = 2;
          goto LAB_004e13e0;
        case 0x60:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x18);
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          uVar24 = param_1[2];
          sVar46 = *(short *)((long)param_1 + 0x12);
          *pfVar20 = fVar75 * (fVar77 + (float)(int)sVar31);
          pfVar20[1] = fVar76 * (fVar78 + (float)(int)sVar38);
          pfVar20[3] = fVar75 * ((float)(int)sVar31 + (float)(int)(short)uVar24 + fVar77);
          pfVar20[4] = fVar76 * ((float)(int)sVar38 + (float)(int)sVar46 + fVar78);
          if (puVar8[0x22] == '\0') {
            uVar24 = param_1[1];
            *(undefined4 *)(puVar8 + 0x2c) = 0;
            DAT_00bf600c = CONCAT13(lift_load(&DAT_00bf600c, 3, 1),(int3)uVar24);
          }
          else {
            DAT_00bf600c = DAT_00bf600c | 0xffffff;
          }
          FUN_004e6258((undefined8)(*(undefined2 *)(puVar8 + 0x24)), (uint)(0xff));
          iVar21 = 0x800100;
          iVar14 = 6;
          iVar22 = 2;
          goto LAB_004e13ec;
        case 100:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x28);
          sVar46 = *(short *)((long)param_1 + 0x14);
          sVar52 = *(short *)((long)param_1 + 0x16);
          sVar31 = *(short *)((long)param_1 + 0xc);
          sVar38 = *(short *)((long)param_1 + 0xe);
          fVar35 = (float)NEON_ucvtf((uint)(byte)param_1[2]);
          fVar43 = (float)NEON_ucvtf((uint)*(byte *)((long)param_1 + 0x11));
          *pfVar20 = fVar35;
          pfVar20[1] = fVar43;
          pfVar20[2] = fVar75 * (fVar77 + (float)(int)sVar31);
          pfVar20[3] = fVar76 * (fVar78 + (float)(int)sVar38);
          pfVar20[7] = fVar75 * ((float)(int)sVar46 + (float)(int)sVar31 + fVar77);
          pfVar20[8] = fVar76 * ((float)(int)sVar52 + (float)(int)sVar38 + fVar78);
          pfVar20[5] = fVar35 + (float)(int)sVar46;
          pfVar20[6] = fVar43 + (float)(int)sVar52;
          FUN_004e3c78((long)(param_1), (void *)(pfVar20));
          break;
        case 0x68:
          puVar17 = (undefined8 *)xpLibgpu_GetGuMemory(0x50);
          uVar23 = (uint)param_1[2];
          uVar3 = (ushort)param_1[2];
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = (ushort)(uVar23 >> 5) & 3;
          *(uint *)puVar8 = uVar23 >> 7 & 3;
          *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
          uVar29 = uVar23 >> 2 & 0x200 | (uVar23 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar23 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          fVar32 = *(float *)((long)param_1 + 0x14);
          fVar40 = *(float *)(param_1 + 3);
          fVar48 = *(float *)((long)param_1 + 0x24);
          fVar54 = *(float *)(param_1 + 5);
          fVar35 = *(float *)((long)param_1 + 0x34);
          fVar43 = *(float *)(param_1 + 7);
          fVar33 = *(float *)((long)param_1 + 0x44);
          fVar41 = *(float *)(param_1 + 9);
          uVar73 = *(undefined8 *)((long)param_1 + 0x2c);
          uVar27 = *(undefined8 *)((long)param_1 + 0x3c);
          uVar28 = *(undefined8 *)((long)param_1 + 0x4c);
          *puVar17 = (undefined8)(*(undefined8 *)((long)param_1 + 0x1c));
          *(undefined8 *)((long)puVar17 + 0x14) = uVar73;
          puVar17[5] = (undefined8)(uVar27);
          *(undefined8 *)((long)puVar17 + 0x3c) = uVar28;
          *(float *)(puVar17 + 1) = fVar75 * (fVar32 + fVar77);
          *(float *)((long)puVar17 + 0xc) = fVar76 * (fVar40 + fVar78);
          *(float *)((long)puVar17 + 0x1c) = fVar75 * (fVar48 + fVar77);
          *(float *)(puVar17 + 4) = fVar76 * (fVar54 + fVar78);
          *(float *)(puVar17 + 6) = fVar75 * (fVar35 + fVar77);
          *(float *)((long)puVar17 + 0x34) = fVar76 * (fVar43 + fVar78);
          *(float *)((long)puVar17 + 0x44) = fVar75 * (fVar33 + fVar77);
          *(float *)(puVar17 + 9) = fVar76 * (fVar41 + fVar78);
          FUN_004e4b58((long)(param_1), (undefined8 *)(puVar17));
          break;
        case 0x6c:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x28);
          fVar48 = *(float *)(param_1 + 3);
          fVar54 = *(float *)((long)param_1 + 0x1c);
          fVar35 = *(float *)(param_1 + 4);
          fVar33 = *(float *)((long)param_1 + 0x24);
          fVar40 = *(float *)(param_1 + 2) + fVar77;
          uVar69 = (decltype(uVar69))SUB41(fVar40,0);
          uVar70 = (undefined1)((uint)fVar40 >> 8);
          uVar71 = (undefined2)((uint)fVar40 >> 0x10);
          fVar32 = *(float *)((long)param_1 + 0x14) + fVar78;
          uVar66 = (decltype(uVar66))SUB41(fVar32,0);
          uVar67 = (undefined1)((uint)fVar32 >> 8);
          uVar68 = (undefined2)((uint)fVar32 >> 0x10);
          fVar41 = fVar35 + *(float *)(param_1 + 2) + fVar77;
          uVar62 = (decltype(uVar62))SUB41(fVar41,0);
          uVar64 = (undefined1)((uint)fVar41 >> 8);
          uVar65 = (undefined2)((uint)fVar41 >> 0x10);
          fVar43 = fVar33 + *(float *)((long)param_1 + 0x14) + fVar78;
          uVar59 = (decltype(uVar59))SUB41(fVar43,0);
          uVar60 = (undefined1)((uint)fVar43 >> 8);
          uVar61 = (undefined2)((uint)fVar43 >> 0x10);
          if ((*(byte *)((long)param_1 + 0xc) >> 5 & 1) == 0) {
            fVar40 = fVar75 * fVar40;
            uVar69 = (decltype(uVar69))SUB41(fVar40,0);
            uVar70 = (undefined1)((uint)fVar40 >> 8);
            uVar71 = (undefined2)((uint)fVar40 >> 0x10);
            fVar41 = fVar75 * fVar41;
            uVar62 = (decltype(uVar62))SUB41(fVar41,0);
            uVar64 = (undefined1)((uint)fVar41 >> 8);
            uVar65 = (undefined2)((uint)fVar41 >> 0x10);
            fVar32 = fVar76 * fVar32;
            uVar66 = (decltype(uVar66))SUB41(fVar32,0);
            uVar67 = (undefined1)((uint)fVar32 >> 8);
            uVar68 = (undefined2)((uint)fVar32 >> 0x10);
            fVar43 = fVar76 * fVar43;
            uVar59 = (decltype(uVar59))SUB41(fVar43,0);
            uVar60 = (undefined1)((uint)fVar43 >> 8);
            uVar61 = (undefined2)((uint)fVar43 >> 0x10);
          }
          pfVar20[2] = (float)CONCAT22(uVar71,CONCAT11(uVar70,uVar69));
          pfVar20[3] = (float)CONCAT22(uVar68,CONCAT11(uVar67,uVar66));
          pfVar20[7] = (float)CONCAT22(uVar65,CONCAT11(uVar64,uVar62));
          pfVar20[8] = (float)CONCAT22(uVar61,CONCAT11(uVar60,uVar59));
          *pfVar20 = fVar48;
          pfVar20[1] = fVar54;
          pfVar20[5] = fVar48 + fVar35;
          pfVar20[6] = fVar54 + fVar33;
          FUN_004e3ef4(param_1);
          break;
        case 0x70:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x30);
          fVar43 = *(float *)((long)param_1 + 0xc) + fVar77;
          uVar62 = (decltype(uVar62))SUB41(fVar43,0);
          uVar64 = (undefined1)((uint)fVar43 >> 8);
          uVar65 = (undefined2)((uint)fVar43 >> 0x10);
          fVar35 = *(float *)(param_1 + 2) + fVar78;
          uVar59 = (decltype(uVar59))SUB41(fVar35,0);
          uVar60 = (undefined1)((uint)fVar35 >> 8);
          uVar61 = (undefined2)((uint)fVar35 >> 0x10);
          fVar40 = *(float *)(param_1 + 3) + fVar77;
          fVar32 = *(float *)((long)param_1 + 0x1c) + fVar78;
          fVar41 = *(float *)((long)param_1 + 0x24) + fVar77;
          fVar33 = *(float *)(param_1 + 5) + fVar78;
          if ((*(byte *)((long)param_1 + 0x23) >> 5 & 1) == 0) {
            fVar43 = fVar75 * fVar43;
            uVar62 = (decltype(uVar62))SUB41(fVar43,0);
            uVar64 = (undefined1)((uint)fVar43 >> 8);
            uVar65 = (undefined2)((uint)fVar43 >> 0x10);
            fVar40 = fVar75 * fVar40;
            fVar41 = fVar75 * fVar41;
            fVar35 = fVar76 * fVar35;
            uVar59 = (decltype(uVar59))SUB41(fVar35,0);
            uVar60 = (undefined1)((uint)fVar35 >> 8);
            uVar61 = (undefined2)((uint)fVar35 >> 0x10);
            fVar32 = fVar76 * fVar32;
            fVar33 = fVar76 * fVar33;
          }
          pfVar20[1] = (float)CONCAT22(uVar65,CONCAT11(uVar64,uVar62));
          pfVar20[2] = (float)CONCAT22(uVar61,CONCAT11(uVar60,uVar59));
          pfVar20[5] = fVar40;
          pfVar20[6] = fVar32;
          pfVar20[9] = fVar41;
          pfVar20[10] = fVar33;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          *pfVar20 = fVar35;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)(*(uint3 *)((long)param_1 + 0x14) | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          pfVar20[4] = fVar35;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[4] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          pfVar20[8] = fVar35;
          uVar61 = *(undefined2 *)(puVar8 + 0x24);
          bVar63 = *(byte *)((long)param_1 + 0x17);
LAB_004e3184:
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(uVar61), (uint)(bVar63));
          iVar21 = 0x80011c;
LAB_004e3194:
          iVar14 = 3;
          iVar22 = 3;
LAB_004e3198:
          subGuMDrawArray(iVar14,iVar21,iVar22,param_4,pfVar20);
          break;
        case 0x74:
          puVar17 = (undefined8 *)xpLibgpu_GetGuMemory(0x54);
          uVar23 = (uint)param_1[2];
          uVar3 = (ushort)param_1[2];
          *(ushort *)(puVar8 + 4) = uVar3;
          *(ushort *)(puVar8 + 0x24) = (ushort)(uVar23 >> 5) & 3;
          *(uint *)puVar8 = uVar23 >> 7 & 3;
          *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
          uVar29 = uVar23 >> 2 & 0x200 | (uVar23 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar23 & 0x3000) != 0;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          uVar27 = *(undefined8 *)((long)param_1 + 0x1c);
          uVar24 = param_1[6];
          uVar73 = *(undefined8 *)((long)param_1 + 0x44);
          fVar43 = *(float *)((long)param_1 + 0x14) + fVar77;
          uVar62 = (decltype(uVar62))SUB41(fVar43,0);
          uVar64 = (undefined1)((uint)fVar43 >> 8);
          uVar65 = (undefined2)((uint)fVar43 >> 0x10);
          fVar35 = *(float *)(param_1 + 3) + fVar78;
          uVar59 = (decltype(uVar59))SUB41(fVar35,0);
          uVar60 = (undefined1)((uint)fVar35 >> 8);
          uVar61 = (undefined2)((uint)fVar35 >> 0x10);
          fVar40 = *(float *)(param_1 + 5) + fVar77;
          fVar32 = *(float *)((long)param_1 + 0x2c) + fVar78;
          fVar41 = *(float *)((long)param_1 + 0x3c) + fVar77;
          fVar33 = *(float *)(param_1 + 8) + fVar78;
          if ((*(byte *)((long)param_1 + 0xc) >> 5 & 1) == 0) {
            fVar43 = fVar75 * fVar43;
            uVar62 = (decltype(uVar62))SUB41(fVar43,0);
            uVar64 = (undefined1)((uint)fVar43 >> 8);
            uVar65 = (undefined2)((uint)fVar43 >> 0x10);
            fVar40 = fVar75 * fVar40;
            fVar41 = fVar75 * fVar41;
            fVar35 = fVar76 * fVar35;
            uVar59 = (decltype(uVar59))SUB41(fVar35,0);
            uVar60 = (undefined1)((uint)fVar35 >> 8);
            uVar61 = (undefined2)((uint)fVar35 >> 0x10);
            fVar32 = fVar76 * fVar32;
            fVar33 = fVar76 * fVar33;
          }
          *(uint *)((long)puVar17 + 0xc) = CONCAT22(uVar65,CONCAT11(uVar64,uVar62));
          *(uint *)(puVar17 + 2) = CONCAT22(uVar61,CONCAT11(uVar60,uVar59));
          *(float *)(puVar17 + 5) = fVar40;
          *(float *)((long)puVar17 + 0x2c) = fVar32;
          *(float *)((long)puVar17 + 0x44) = fVar41;
          *(float *)(puVar17 + 9) = fVar33;
          *puVar17 = (undefined8)(uVar27);
          *(ulong *)((long)puVar17 + 0x1c) = uVar24;
          puVar17[7] = (undefined8)(uVar73);
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[1];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 9);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 10);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          *(uint *)(puVar17 + 1) = uVar29;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x24);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x25);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x26);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            *(uint *)((long)puVar17 + 0x24) = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[7];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x39);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x3a);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
            *(undefined4 *)((long)puVar17 + 0x24) = 0xffffffff;
          }
          *(uint *)(puVar17 + 8) = uVar29;
          FUN_004e4170(param_1);
          break;
        case 0x78:
          pfVar20 = (float *)xpLibgpu_GetGuMemory(0x40);
          fVar41 = *(float *)((long)param_1 + 0xc) + fVar77;
          uVar69 = (decltype(uVar69))SUB41(fVar41,0);
          uVar70 = (undefined1)((uint)fVar41 >> 8);
          uVar71 = (undefined2)((uint)fVar41 >> 0x10);
          fVar33 = *(float *)(param_1 + 2) + fVar78;
          uVar66 = (decltype(uVar66))SUB41(fVar33,0);
          uVar67 = (undefined1)((uint)fVar33 >> 8);
          uVar68 = (undefined2)((uint)fVar33 >> 0x10);
          fVar43 = *(float *)(param_1 + 3) + fVar77;
          uVar62 = (decltype(uVar62))SUB41(fVar43,0);
          uVar64 = (undefined1)((uint)fVar43 >> 8);
          uVar65 = (undefined2)((uint)fVar43 >> 0x10);
          fVar35 = *(float *)((long)param_1 + 0x1c) + fVar78;
          uVar59 = (decltype(uVar59))SUB41(fVar35,0);
          uVar60 = (undefined1)((uint)fVar35 >> 8);
          uVar61 = (undefined2)((uint)fVar35 >> 0x10);
          fVar54 = *(float *)((long)param_1 + 0x24) + fVar77;
          fVar48 = *(float *)(param_1 + 5) + fVar78;
          fVar40 = *(float *)(param_1 + 6) + fVar77;
          fVar32 = *(float *)((long)param_1 + 0x34) + fVar78;
          if ((*(byte *)((long)param_1 + 0x23) >> 5 & 1) == 0) {
            fVar41 = fVar75 * fVar41;
            uVar69 = (decltype(uVar69))SUB41(fVar41,0);
            uVar70 = (undefined1)((uint)fVar41 >> 8);
            uVar71 = (undefined2)((uint)fVar41 >> 0x10);
            fVar43 = fVar75 * fVar43;
            uVar62 = (decltype(uVar62))SUB41(fVar43,0);
            uVar64 = (undefined1)((uint)fVar43 >> 8);
            uVar65 = (undefined2)((uint)fVar43 >> 0x10);
            fVar54 = fVar75 * fVar54;
            fVar40 = fVar75 * fVar40;
            fVar33 = fVar76 * fVar33;
            uVar66 = (decltype(uVar66))SUB41(fVar33,0);
            uVar67 = (undefined1)((uint)fVar33 >> 8);
            uVar68 = (undefined2)((uint)fVar33 >> 0x10);
            fVar35 = fVar76 * fVar35;
            uVar59 = (decltype(uVar59))SUB41(fVar35,0);
            uVar60 = (undefined1)((uint)fVar35 >> 8);
            uVar61 = (undefined2)((uint)fVar35 >> 0x10);
            fVar48 = fVar76 * fVar48;
            fVar32 = fVar76 * fVar32;
          }
          pfVar20[1] = (float)CONCAT22(uVar71,CONCAT11(uVar70,uVar69));
          pfVar20[2] = (float)CONCAT22(uVar68,CONCAT11(uVar67,uVar66));
          pfVar20[5] = (float)CONCAT22(uVar65,CONCAT11(uVar64,uVar62));
          pfVar20[6] = (float)CONCAT22(uVar61,CONCAT11(uVar60,uVar59));
          pfVar20[9] = fVar54;
          pfVar20[10] = fVar48;
          pfVar20[0xd] = fVar40;
          pfVar20[0xe] = fVar32;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[1] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          *pfVar20 = fVar35;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)(*(uint3 *)((long)param_1 + 0x14) | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          pfVar20[4] = fVar35;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)((uint3)param_1[4] | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          pfVar20[8] = fVar35;
          if (puVar8[0x22] == '\0') {
            fVar35 = (float)(*(uint3 *)((long)param_1 + 0x2c) | 0xff000000);
          }
          else {
            fVar35 = -NAN;
          }
          pfVar20[0xc] = fVar35;
          uVar61 = *(undefined2 *)(puVar8 + 0x24);
          bVar63 = *(byte *)((long)param_1 + 0x17);
LAB_004e13d8:
          DAT_00bf600c = DAT_00bf600c | 0xffffff;
          FUN_004e6258((undefined8)(uVar61), (uint)(bVar63));
          iVar14 = 4;
LAB_004e13e0:
          iVar21 = 0x80011c;
LAB_004e13e8:
          iVar22 = 4;
LAB_004e13ec:
          subGuDrawArray(iVar14,iVar21,iVar22,param_4,pfVar20);
          break;
        case 0x7c:
          puVar17 = (undefined8 *)xpLibgpu_GetGuMemory(0x70);
          uVar23 = (uint)param_1[2];
          uVar3 = (ushort)param_1[2];
          *(ushort *)(puVar8 + 4) = uVar3;
          *(uint *)puVar8 = uVar23 >> 7 & 3;
          uVar29 = uVar23 >> 2 & 0x200 | (uVar23 >> 4 & 1) << 8;
          puVar8[0x31] = (uVar23 & 0x3000) != 0;
          *(ushort *)(puVar8 + 0x24) = (ushort)(uVar23 >> 5) & 3;
          *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | uVar3 & 0xf;
          uVar26 = param_1[6];
          uVar73 = *(undefined8 *)((long)param_1 + 0x44);
          uVar24 = param_1[0xb];
          fVar41 = *(float *)((long)param_1 + 0x14) + fVar77;
          uVar69 = (decltype(uVar69))SUB41(fVar41,0);
          uVar70 = (undefined1)((uint)fVar41 >> 8);
          uVar71 = (undefined2)((uint)fVar41 >> 0x10);
          fVar33 = *(float *)(param_1 + 3) + fVar78;
          uVar66 = (decltype(uVar66))SUB41(fVar33,0);
          uVar67 = (undefined1)((uint)fVar33 >> 8);
          uVar68 = (undefined2)((uint)fVar33 >> 0x10);
          fVar43 = *(float *)(param_1 + 5) + fVar77;
          uVar62 = (decltype(uVar62))SUB41(fVar43,0);
          uVar64 = (undefined1)((uint)fVar43 >> 8);
          uVar65 = (undefined2)((uint)fVar43 >> 0x10);
          fVar35 = *(float *)((long)param_1 + 0x2c) + fVar78;
          uVar59 = (decltype(uVar59))SUB41(fVar35,0);
          uVar60 = (undefined1)((uint)fVar35 >> 8);
          uVar61 = (undefined2)((uint)fVar35 >> 0x10);
          fVar54 = *(float *)((long)param_1 + 0x3c) + fVar77;
          fVar48 = *(float *)(param_1 + 8) + fVar78;
          fVar40 = *(float *)(param_1 + 10) + fVar77;
          fVar32 = *(float *)((long)param_1 + 0x54) + fVar78;
          if ((*(byte *)((long)param_1 + 0xc) >> 5 & 1) == 0) {
            fVar41 = fVar75 * fVar41;
            uVar69 = (decltype(uVar69))SUB41(fVar41,0);
            uVar70 = (undefined1)((uint)fVar41 >> 8);
            uVar71 = (undefined2)((uint)fVar41 >> 0x10);
            fVar43 = fVar75 * fVar43;
            uVar62 = (decltype(uVar62))SUB41(fVar43,0);
            uVar64 = (undefined1)((uint)fVar43 >> 8);
            uVar65 = (undefined2)((uint)fVar43 >> 0x10);
            fVar54 = fVar75 * fVar54;
            fVar40 = fVar75 * fVar40;
            fVar33 = fVar76 * fVar33;
            uVar66 = (decltype(uVar66))SUB41(fVar33,0);
            uVar67 = (undefined1)((uint)fVar33 >> 8);
            uVar68 = (undefined2)((uint)fVar33 >> 0x10);
            fVar35 = fVar76 * fVar35;
            uVar59 = (decltype(uVar59))SUB41(fVar35,0);
            uVar60 = (undefined1)((uint)fVar35 >> 8);
            uVar61 = (undefined2)((uint)fVar35 >> 0x10);
            fVar48 = fVar76 * fVar48;
            fVar32 = fVar76 * fVar32;
          }
          *puVar17 = (undefined8)(*(undefined8 *)((long)param_1 + 0x1c));
          *(ulong *)((long)puVar17 + 0x1c) = uVar26;
          puVar17[7] = (undefined8)(uVar73);
          *(ulong *)((long)puVar17 + 0x54) = uVar24;
          *(uint *)((long)puVar17 + 0xc) = CONCAT22(uVar71,CONCAT11(uVar70,uVar69));
          *(uint *)(puVar17 + 2) = CONCAT22(uVar68,CONCAT11(uVar67,uVar66));
          *(uint *)(puVar17 + 5) = CONCAT22(uVar65,CONCAT11(uVar64,uVar62));
          *(uint *)((long)puVar17 + 0x2c) = CONCAT22(uVar61,CONCAT11(uVar60,uVar59));
          *(float *)((long)puVar17 + 0x44) = fVar54;
          *(float *)(puVar17 + 9) = fVar48;
          *(float *)(puVar17 + 0xc) = fVar40;
          *(float *)((long)puVar17 + 100) = fVar32;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[1];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 9);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 10);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
          }
          *(uint *)(puVar17 + 1) = uVar29;
          if (puVar8[0x22] == '\0') {
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x24);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x25);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x26);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            *(uint *)((long)puVar17 + 0x24) = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            iVar21 = *(int *)(puVar8 + 0x28);
            uVar29 = iVar21 * (uint)(byte)param_1[7];
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x39);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x3a);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            *(uint *)(puVar17 + 8) = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
            uVar29 = iVar21 * (uint)*(byte *)((long)param_1 + 0x4c);
            uVar23 = iVar21 * (uint)*(byte *)((long)param_1 + 0x4d);
            uVar30 = iVar21 * (uint)*(byte *)((long)param_1 + 0x4e);
            if (0xfe < uVar29) {
              uVar29 = 0xff;
            }
            if (0xfe < uVar23) {
              uVar23 = 0xff;
            }
            if (0xfe < uVar30) {
              uVar30 = 0xff;
            }
            uVar29 = uVar29 | uVar30 << 0x10 | uVar23 << 8 | 0xff000000;
          }
          else {
            uVar29 = 0xffffffff;
            *(undefined4 *)((long)puVar17 + 0x24) = 0xffffffff;
            *(undefined4 *)(puVar17 + 8) = 0xffffffff;
          }
          *(uint *)((long)puVar17 + 0x5c) = uVar29;
          FUN_004e4558(param_1);
          break;
        case 0xe1:
          if ((*param_1 & 3) == 2) {
            *(ushort *)(puVar8 + 0x1c) = (ushort)param_1[1] & 0x200;
            *(ushort *)(puVar8 + 0x1e) = (ushort)param_1[1] & 0x400;
            uVar24 = param_1[1];
            uVar23 = (uint)uVar24;
            puVar8[0x31] = 0;
            *(short *)(puVar8 + 4) = (short)(uVar23 & 0x9ff);
            *(uint *)puVar8 = uVar23 >> 7 & 3;
            uVar29 = uVar23 >> 2 & 0x200 | ((uVar23 & 0x9ff) >> 4 & 1) << 8;
            *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
            *(ushort *)(puVar8 + 0x24) = (ushort)((uVar23 & 0xffff) >> 5) & 3;
            *(short *)(puVar8 + 8) = (short)uVar29;
            *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | (ushort)uVar24 & 0xf;
            uVar29 = *(uint *)((long)param_1 + 0xc) >> 0xc;
            *(ushort *)(puVar8 + 0x14) = (ushort)uVar29 & 0xf8;
            uVar23 = *(uint *)((long)param_1 + 0xc) >> 7;
            *(ushort *)(puVar8 + 0x12) = (ushort)uVar23 & 0xf8;
            uVar30 = -(*(uint *)((long)param_1 + 0xc) >> 2 & 0x3ffffff8);
            *(ushort *)(puVar8 + 0x18) = (ushort)uVar30 & 0xf8;
            uVar4 = (uint)*(ushort *)((long)param_1 + 0xc) * -8;
            *(ushort *)(puVar8 + 0x16) = (ushort)uVar4 & 0xf8;
            if (((uVar30 | uVar23 | uVar29 | uVar4) & 0xf8) != 0) goto LAB_004e27a8;
LAB_004e2744:
            plVar18 = (long *)(*(long **)puVar9);
            puVar8[0x1a] = 0;
            pcVar25 = (code *)(*(void **)(*plVar18 + 0x98));
            goto LAB_004e281c;
          }
          uVar24 = param_1[1];
          uVar23 = (uint)uVar24;
          puVar8[0x31] = 0;
          *(short *)(puVar8 + 4) = (short)(uVar23 & 0x9ff);
          *(uint *)puVar8 = uVar23 >> 7 & 3;
          uVar29 = uVar23 >> 2 & 0x200 | ((uVar23 & 0x9ff) >> 4 & 1) << 8;
          *(short *)(puVar8 + 6) = (short)((uVar23 & 0xf) << 6);
          *(ushort *)(puVar8 + 0x24) = (ushort)((uVar23 & 0xffff) >> 5) & 3;
          *(short *)(puVar8 + 8) = (short)uVar29;
          *(ushort *)(puVar8 + 10) = (ushort)(uVar29 >> 4) | (ushort)uVar24 & 0xf;
          break;
        case 0xe2:
          uVar29 = (uint)param_1[1];
          uVar23 = -(uVar29 >> 2 & 0x3ffffff8);
          *(ushort *)(puVar8 + 0x12) = (ushort)(uVar29 >> 7) & 0xf8;
          *(ushort *)(puVar8 + 0x14) = (ushort)(uVar29 >> 0xc) & 0xf8;
          *(ushort *)(puVar8 + 0x16) = (ushort)(uVar29 * -8) & 0xf8;
          *(ushort *)(puVar8 + 0x18) = (ushort)uVar23 & 0xf8;
          if (((uVar29 >> 7 | uVar29 >> 0xc | uVar29 * -8 | uVar23) & 0xf8) == 0) goto LAB_004e2744;
LAB_004e27a8:
          plVar18 = (long *)(*(long **)puVar9);
          puVar8[0x1a] = 1;
          pcVar25 = (code *)(*(void **)(*plVar18 + 0x98));
LAB_004e27bc:
          lift_fcall((unsigned long)((unsigned long)pcVar25), plVar18,1);
          break;
        case 0xe6:
          break;
        case 0xf0:
          FUN_004e51fc((long)(param_1));
          break;
        case 0xf1:
          fVar75 = *(float *)((long)param_1 + 0xc) * *(float *)(puVar6 + 8);
          fVar76 = *(float *)((long)param_1 + 0xc) * *(float *)puVar6;
          break;
        case 0xf2:
          iVar21 = *(int *)((long)param_1 + 0xc);
          uVar29 = *(uint *)lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8);
          *(undefined4 *)lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8) = 0xffffffff;
          *(undefined **)puVar7 = puVar10 + (ulong)(iVar21 != 0) * 0x18;
          xpLibgpu_BuffersSet(uVar29);
          break;
        case 0xf3:
          local_9e = (undefined2)*(undefined4 *)((long)param_1 + 0xc);
          local_a0 = (undefined2)((uint)*(undefined4 *)((long)param_1 + 0xc) >> 0x10);
          local_9a = (undefined2)param_1[2];
          local_9c = (undefined2)(param_1[2] >> 0x10);
          XpPs1VRam_moveImage((PS1_RECT *)&local_a0,(uint)*(ushort *)((long)param_1 + 0x14),
                     (uint)(ushort)param_1[3]);
          break;
        case 0xf4:
          if ((void *)param_1[2] != (void *)0x0) {
            lift_fcall((unsigned long)(param_1[2]), param_1[3]);
          }
          lift_icall((void *)(**(long **)puVar9 + 0x98), *(long **)puVar9,0);
          fVar75 = *(float *)(puVar6 + 8);
          fVar76 = *(float *)puVar6;
          break;
        case 0xf5:
          if ((0 < (int)*(uint *)((long)param_1 + 0xc)) &&
             ((*(uint *)((long)param_1 + 0xc) & 1) != 0)) {
            plVar18 = (long *)(*(long **)puVar9);
            puVar8[0x31] = 0;
            pcVar25 = (code *)(*(void **)(*plVar18 + 0x90));
            goto LAB_004e27bc;
          }
          plVar18 = (long *)(*(long **)puVar9);
          puVar8[0x31] = 1;
          pcVar25 = (code *)(*(void **)(*plVar18 + 0x90));
LAB_004e281c:
          lift_fcall((unsigned long)((unsigned long)pcVar25), plVar18,0);
          break;
        case 0xf7:
          uVar36 = 1;
          if (*(int *)((long)param_1 + 0xc) != 0) {
            uVar36 = 2;
          }
          *(undefined4 *)(puVar8 + 0x28) = uVar36;
        }
switchD_004e145c_caseD_e6:
        param_1 = (ulong *)(*param_1 & 0xfffffffffffffffc);
      } while (param_1 != (ulong *)0x0);
    }
  }
LAB_004e33b0:
  if (*(long *)(lVar5 + 0x28) != local_98) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_FUN_004dbcdc(0x3dbcdcUL, (void *)static_cast<void (*)(ulong *, undefined8, undefined8, void *)>(&FUN_004dbcdc));
