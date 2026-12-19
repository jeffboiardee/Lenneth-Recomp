#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004db09c(float param_1,float param_2,long param_3,uint param_4);
extern "C" void FUN_004e6258(undefined8 param_1,uint param_2) LIFT_C_LABEL("FUN_004e6258");
// FUN_004e4b58 @ 0x4e4b58

void FUN_004e4b58(long param_1,undefined8 *param_2) LIFT_C_LABEL("FUN_004e4b58");
void FUN_004e4b58(long param_1,undefined8 *param_2)

{
  float fVar1;
  float fVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  uint uVar13;
  long *plVar14;
  undefined8 *puVar15;
  ulong uVar16;
  void *pvVar17;
  undefined2 uVar18;
  uint uVar19;
  int iVar20;
  undefined8 *puVar21;
  code *pcVar22;
  undefined2 uVar23;
  uint uVar24;
  uint uVar25;
  uint uVar26;
  float fVar27;
  float fVar28;
  float fVar29;
  undefined4 uVar30;
  float fVar31;
  float fVar32;
  undefined4 uVar33;
  undefined8 uVar34;
  float fVar35;
  undefined8 uVar36;
  
  puVar12 = (decltype(puVar12))lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8);
  uVar13 = lift_icall((void *)(**(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) + 0x88), *(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8));
  puVar11 = (decltype(puVar11))lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8);
  uVar24 = *(uint *)(param_1 + 0x10);
  *(ushort *)((*(unsigned char **)&PTR_g_xpDEnv_00bc38b8) + 0x24) = (ushort)(uVar24 >> 5) & 3;
  *(uint *)puVar11 = uVar24 >> 7 & 3;
  *(short *)(puVar11 + 6) = (short)((uVar24 & 0xf) << 6);
  uVar19 = uVar24 >> 2 & 0x200 | (uVar24 >> 4 & 1) << 8;
  *(short *)(puVar11 + 8) = (short)uVar19;
  *(ushort *)(puVar11 + 4) = (ushort)uVar24;
  *(ushort *)(puVar11 + 10) = (ushort)(uVar19 >> 4) | (ushort)uVar24 & 0xf;
  puVar11[0x31] = (uVar24 & 0x3000) != 0;
  if ((uVar24 & 0x3000) != 0) {
    lift_icall((void *)(**(long **)puVar12 + 0x90), *(long **)puVar12,0);
  }
  if (puVar11[0x22] == '\0') {
    bVar5 = *(byte *)(param_1 + 8);
    iVar20 = *(int *)(puVar11 + 0x28);
    bVar3 = *(byte *)(param_1 + 9);
    bVar4 = *(byte *)(param_1 + 10);
    *(undefined4 *)(puVar11 + 0x2c) = 0;
    uVar19 = iVar20 * (uint)bVar5;
    uVar24 = iVar20 * (uint)bVar3;
    if (uVar19 < 0x100) {
      uVar25 = 0;
    }
    else {
      uVar25 = uVar19 - 0xff;
      if (bVar5 < 0x81) {
        uVar25 = 0;
      }
      uVar19 = 0xff;
    }
    uVar26 = iVar20 * (uint)bVar4;
    if (0xff < uVar24) {
      if (0x80 < bVar3) {
        uVar25 = uVar25 | uVar24 * 0x100 - 0xff00;
      }
      uVar24 = 0xff;
    }
    if (0xff < uVar26) {
      if (0x80 < bVar4) {
        uVar25 = uVar25 | uVar26 * 0x10000 - 0xff0000;
      }
      uVar26 = 0xff;
    }
    *(uint *)(puVar11 + 0x2c) = uVar25;
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((uVar19 | uVar24 << 8 | uVar26 << 0x10) & 0xffffff | (*(int32_t *)&DAT_00bf600c) & 0xff000000);
  }
  else {
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xffffff);
  }
  FUN_004e6258((undefined8)(*(undefined2 *)(puVar11 + 0x24)), (uint)(*(undefined1 *)(param_1 + 0xd)));
  uVar19 = (decltype(uVar19))lift_load(&DAT_00bf600c, 0, 8);
  bVar5 = *(byte *)(param_1 + 0xc);
  if (bVar5 == 0) {
    pvVar17 = (void *)(ulong)*(uint *)puVar11;
    uVar16 = lift_icall((void *)(**(long **)puVar12 + 0x28), *(long **)puVar12,puVar11,*(undefined2 *)(param_1 + 0xe),pvVar17,0,0,0,0x100
                        ,0x100);
    subGuDrawArray(4,0x800102,4,pvVar17,param_2);
    if ((((uVar16 & 1) != 0) && (*(short *)(puVar11 + 0x24) != 0)) && (puVar11[0x20] != '\0')) {
      uVar23 = *(undefined2 *)(param_1 + 0xe);
      glEnable(0xbe2);
      glGetError();
      pvVar17 = (void *)(ulong)*(uint *)puVar11;
      lift_icall((void *)(**(long **)puVar12 + 0x28), *(long **)puVar12,puVar11,uVar23,pvVar17,1,0,0,0x100,0x100);
      uVar19 = (decltype(uVar19))lift_load(&DAT_00bf600c, 0, 8);
      *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xff000000);
      subGuDrawArray(4,0x800102,4,pvVar17,param_2);
      *(uint32_t *)&DAT_00bf600c = (uint32_t)(CONCAT13((char)(uVar19 >> 0x18),(undefined3)(*(int32_t *)&DAT_00bf600c)));
    }
    if ((*(uint *)(puVar11 + 0x2c) != 0) && (*(short *)(puVar11 + 0x24) != 2)) {
      *(uint32_t *)&DAT_00bf600c = (uint32_t)(*(uint *)(puVar11 + 0x2c) | 0xff000000);
      glBlendEquation(0x8006);
      glGetError();
      glBlendFunc(0x302,1);
      glGetError();
      subGuDrawArray(4,0x800102,4,pvVar17,param_2);
    }
    goto LAB_004e519c;
  }
  if ((bVar5 >> 6 & 1) == 0) {
    if ((char)bVar5 < '\0') {
      iVar20 = *(int *)(param_1 + 0x58);
      plVar14 = (long *)(*(long **)puVar12);
      if (iVar20 == 0) {
        uVar23 = 0x100;
        uVar16 = 0xffffffff;
        pcVar22 = (code *)(*(void **)(*plVar14 + 0x28));
        iVar20 = 2;
        uVar18 = 0x100;
        uVar36 = 0;
        uVar34 = 0;
        goto LAB_004e4e8c;
      }
      lift_icall((void *)(*plVar14 + 0x20), plVar14,iVar20);
      lift_icall((void *)(**(long **)puVar12 + 0x50), *(long **)puVar12,iVar20);
    }
  }
  else {
    iVar20 = *(int *)puVar11;
    if ((iVar20 == 1) && (iVar20 = 4, (bVar5 & 4) == 0)) {
      iVar20 = 1;
    }
    plVar14 = (long *)(*(long **)puVar12);
    uVar23 = *(undefined2 *)(param_1 + 0x56);
    uVar16 = (ulong)*(ushort *)(param_1 + 0xe);
    uVar34 = *(undefined8 *)(param_1 + 0x58);
    uVar36 = *(undefined8 *)(param_1 + 0x60);
    uVar18 = *(undefined2 *)(param_1 + 0x54);
    pcVar22 = (code *)(*(void **)(*plVar14 + 0x28));
LAB_004e4e8c:
    lift_fcall((unsigned long)((unsigned long)pcVar22), plVar14,lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8),uVar16,iVar20,0,uVar36,uVar34,uVar18,uVar23);
  }
  puVar15 = (undefined8 *)lift_icall((void *)(**(long **)puVar12 + 0x38), *(long **)puVar12);
  puVar10 = (decltype(puVar10))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
  uVar34 = (decltype(uVar34))NEON_fmov(0xbf800000,4);
  fVar27 = (float)param_2[1];
  fVar28 = lift_f32hi((uint64_t)(param_2[1]));
  uVar36 = **(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
  uVar6 = (undefined1)uVar19;
  *(undefined1 *)(puVar15 + 1) = uVar6;
  uVar7 = (undefined1)(uVar19 >> 8);
  *(undefined1 *)((long)puVar15 + 9) = uVar7;
  uVar8 = (undefined1)(uVar19 >> 0x10);
  *(undefined1 *)((long)puVar15 + 10) = uVar8;
  uVar36 = (decltype(uVar36))NEON_ucvtf(uVar36,4);
  fVar32 = lift_f32lo((uint64_t)(uVar34));
  fVar35 = lift_f32hi((uint64_t)(uVar34));
  uVar9 = (undefined1)(uVar19 >> 0x18);
  *(undefined1 *)((long)puVar15 + 0xb) = uVar9;
  *puVar15 = CONCAT44((fVar28 + fVar28) / lift_f32hi((uint64_t)(uVar36)) + fVar35,
                      (fVar27 + fVar27) / lift_f32lo((uint64_t)(uVar36)) + fVar32);
  *(undefined8 *)((long)puVar15 + 0xc) = *param_2;
  puVar21 = (undefined8 *)(*(undefined8 **)puVar10);
  uVar34 = *puVar21;
  fVar27 = lift_f32lo(*(undefined8 *)((long)param_2 + 0x1c));
  fVar28 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_2 + 0x1c)));
  *(undefined1 *)((long)puVar15 + 0x1c) = uVar6;
  *(undefined1 *)((long)puVar15 + 0x1d) = uVar7;
  uVar34 = (decltype(uVar34))NEON_ucvtf(uVar34,4);
  *(undefined1 *)((long)puVar15 + 0x1e) = uVar8;
  *(undefined1 *)((long)puVar15 + 0x1f) = uVar9;
  *(ulong *)((long)puVar15 + 0x14) =
       CONCAT44((fVar28 + fVar28) / lift_f32hi((uint64_t)(uVar34)) + fVar35,
                (fVar27 + fVar27) / lift_f32lo((uint64_t)(uVar34)) + fVar32);
  fVar27 = *(float *)((long)param_2 + 0x14);
  fVar1 = *(float *)(param_2 + 3);
  *(float *)(puVar15 + 4) = fVar27;
  *(float *)((long)puVar15 + 0x24) = fVar1;
  uVar34 = param_2[6];
  uVar36 = *puVar21;
  *(undefined1 *)(puVar15 + 6) = uVar6;
  *(undefined1 *)((long)puVar15 + 0x31) = uVar7;
  fVar28 = lift_f32lo((uint64_t)(uVar34));
  fVar29 = lift_f32hi((uint64_t)(uVar34));
  uVar34 = (decltype(uVar34))NEON_ucvtf(uVar36,4);
  *(undefined1 *)((long)puVar15 + 0x32) = uVar8;
  *(undefined1 *)((long)puVar15 + 0x33) = uVar9;
  puVar15[5] = CONCAT44((fVar29 + fVar29) / lift_f32hi((uint64_t)(uVar34)) + fVar35,
                        (fVar28 + fVar28) / lift_f32lo((uint64_t)(uVar34)) + fVar32);
  fVar28 = *(float *)(param_2 + 5);
  fVar2 = *(float *)((long)param_2 + 0x2c);
  *(float *)((long)puVar15 + 0x34) = fVar28;
  *(float *)(puVar15 + 7) = fVar2;
  uVar34 = *(undefined8 *)((long)param_2 + 0x44);
  uVar36 = *puVar21;
  *(undefined1 *)((long)puVar15 + 0x44) = uVar6;
  *(undefined1 *)((long)puVar15 + 0x45) = uVar7;
  fVar29 = lift_f32lo((uint64_t)(uVar34));
  fVar31 = lift_f32hi((uint64_t)(uVar34));
  uVar34 = (decltype(uVar34))NEON_ucvtf(uVar36,4);
  *(undefined1 *)((long)puVar15 + 0x46) = uVar8;
  *(undefined1 *)((long)puVar15 + 0x47) = uVar9;
  *(ulong *)((long)puVar15 + 0x3c) =
       CONCAT44((fVar31 + fVar31) / lift_f32hi((uint64_t)(uVar34)) + fVar35,
                (fVar29 + fVar29) / lift_f32lo((uint64_t)(uVar34)) + fVar32);
  fVar29 = *(float *)((long)param_2 + 0x3c);
  fVar31 = *(float *)(param_2 + 8);
  *(float *)(puVar15 + 9) = fVar29;
  *(float *)((long)puVar15 + 0x4c) = fVar31;
  if ((bVar5 >> 4 & 1) == 0) {
    uVar30 = (decltype(uVar30))NEON_ucvtf((uint)*(ushort *)(param_1 + 0x54));
    uVar33 = (decltype(uVar33))NEON_ucvtf((uint)*(ushort *)(param_1 + 0x56));
    FUN_004db09c((float)(uVar30), (float)(uVar33), (long)(puVar15), (uint)(4));
  }
  else {
    *(float *)((long)puVar15 + 0xc) =
         0.5 / (float)*(ushort *)(param_1 + 0x54) +
         *(float *)((long)puVar15 + 0xc) / (float)*(ushort *)(param_1 + 0x54);
    *(float *)(puVar15 + 2) =
         0.5 / (float)*(ushort *)(param_1 + 0x56) +
         *(float *)(puVar15 + 2) / (float)*(ushort *)(param_1 + 0x56);
    *(float *)(puVar15 + 4) =
         0.5 / (float)*(ushort *)(param_1 + 0x54) + fVar27 / (float)*(ushort *)(param_1 + 0x54);
    *(float *)((long)puVar15 + 0x24) =
         0.5 / (float)*(ushort *)(param_1 + 0x56) + fVar1 / (float)*(ushort *)(param_1 + 0x56);
    *(float *)((long)puVar15 + 0x34) =
         0.5 / (float)*(ushort *)(param_1 + 0x54) + fVar28 / (float)*(ushort *)(param_1 + 0x54);
    *(float *)(puVar15 + 7) =
         0.5 / (float)*(ushort *)(param_1 + 0x56) + fVar2 / (float)*(ushort *)(param_1 + 0x56);
    *(float *)(puVar15 + 9) =
         0.5 / (float)*(ushort *)(param_1 + 0x54) + fVar29 / (float)*(ushort *)(param_1 + 0x54);
    *(float *)((long)puVar15 + 0x4c) =
         0.5 / (float)*(ushort *)(param_1 + 0x56) + fVar31 / (float)*(ushort *)(param_1 + 0x56);
  }
  lift_icall((void *)(**(long **)puVar12 + 0x40), *(long **)puVar12,5,4);
  iVar20 = *(int *)(puVar11 + 0x2c);
  if (iVar20 != 0) {
    uVar6 = (undefined1)iVar20;
    *(undefined1 *)(puVar15 + 1) = uVar6;
    *(undefined1 *)((long)puVar15 + 0x1c) = uVar6;
    *(undefined1 *)(puVar15 + 6) = uVar6;
    *(undefined1 *)((long)puVar15 + 0x44) = uVar6;
    uVar6 = (undefined1)((uint)iVar20 >> 8);
    *(undefined1 *)((long)puVar15 + 9) = uVar6;
    uVar7 = (undefined1)((uint)iVar20 >> 0x10);
    *(undefined1 *)((long)puVar15 + 10) = uVar7;
    *(undefined1 *)((long)puVar15 + 0xb) = 0xff;
    *(undefined1 *)((long)puVar15 + 0x1d) = uVar6;
    *(undefined1 *)((long)puVar15 + 0x1e) = uVar7;
    *(undefined1 *)((long)puVar15 + 0x1f) = 0xff;
    *(undefined1 *)((long)puVar15 + 0x31) = uVar6;
    *(undefined1 *)((long)puVar15 + 0x32) = uVar7;
    *(undefined1 *)((long)puVar15 + 0x33) = 0xff;
    *(undefined1 *)((long)puVar15 + 0x45) = uVar6;
    *(undefined1 *)((long)puVar15 + 0x46) = uVar7;
    *(undefined1 *)((long)puVar15 + 0x47) = 0xff;
    glBlendEquation(0x8006);
    glGetError();
    glBlendFunc(0x302,1);
    glGetError();
    lift_icall((void *)(**(long **)puVar12 + 0x40), *(long **)puVar12,5,4);
  }
LAB_004e519c:
                    /* WARNING: Could not recover jumptable at 0x004e51c8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(**(long **)puVar12 + 0x90), *(long **)puVar12,uVar13 & 1);
  return;
}


static lift_fn_register lift_reg_FUN_004e4b58(0x3e4b58UL, (void *)static_cast<void (*)(long, undefined8 *)>(&FUN_004e4b58));
