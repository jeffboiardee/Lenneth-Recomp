// NOTE: hand-fixed: 1 virtual call(s) had dropped the receiver; it is passed again.
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004db09c(float param_1,float param_2,long param_3,uint param_4);
extern "C" void FUN_004e6258(undefined8 param_1,uint param_2) LIFT_C_LABEL("FUN_004e6258");
long NEON_fminnm(...);
// FUN_004e57a4 @ 0x4e57a4

void FUN_004e57a4(long param_1) LIFT_C_LABEL("FUN_004e57a4");
void FUN_004e57a4(long param_1)

{
  int iVar1;
  float fVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  undefined1 uVar10;
  ushort uVar11;
  undefined *puVar12;
  undefined *puVar13;
  undefined *puVar14;
  uint uVar15;
  float *pfVar16;
  undefined8 *puVar17;
  long *plVar18;
  uint uVar19;
  undefined8 *puVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  undefined4 uVar24;
  short sVar25;
  float fVar26;
  undefined4 uVar27;
  float fVar28;
  undefined8 uVar29;
  short sVar30;
  float fVar31;
  undefined4 uVar32;
  float fVar33;
  float fVar34;
  undefined8 uVar35;
  float fVar36;
  float fVar37;
  float fVar38;
  float fVar39;
  float fVar40;
  float fVar41;
  float fVar42;
  float fVar43;
  float fVar44;
  float fVar45;
  float fVar46;
  float fVar47;
  float fVar48;
  float fVar49;
  float fVar50;
  float fVar51;
  
  if (*(int *)lift_load(&PTR_g_offscreen_capture_draw_lifetime_00bc1488, 0, 8) != 0) {
    *(undefined4 *)lift_load(&PTR_g_offscreen_capture_draw_lifetime_00bc1488, 0, 8) = 0;
  }
  puVar13 = (decltype(puVar13))lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8);
  uVar21 = *(uint *)(param_1 + 0x10);
  uVar19 = uVar21 >> 2 & 0x200 | (uVar21 >> 4 & 1) << 8;
  uVar6 = *(ushort *)((*(unsigned char **)&PTR_g_xpDEnv_00bc38b8) + 4);
  *(ushort *)((*(unsigned char **)&PTR_g_xpDEnv_00bc38b8) + 4) = (ushort)uVar21;
  *(ushort *)(puVar13 + 0x24) = (ushort)(uVar21 >> 5) & 3;
  iVar1 = (uVar21 & 0xf) * 0x40;
  *(uint *)puVar13 = uVar21 >> 7 & 3;
  *(short *)(puVar13 + 6) = (short)iVar1;
  *(short *)(puVar13 + 8) = (short)uVar19;
  *(ushort *)(puVar13 + 10) = (ushort)(uVar19 >> 4) | (ushort)uVar21 & 0xf;
  puVar13[0x31] = (uVar21 & 0x3000) != 0;
  puVar14 = (decltype(puVar14))lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8);
  puVar12 = (decltype(puVar12))lift_load(&PTR_g_Env_00bc0128, 0, 8);
  fVar46 = *(float *)(param_1 + 0x68);
  fVar47 = *(float *)(param_1 + 0x6c);
  if ((fVar46 == 0.0) && (fVar47 == 0.0)) {
    fVar46 = (float)((uint)*(ushort *)(param_1 + 0x74) + iVar1);
    uVar19 = (uVar19 - (int)*(short *)((*(unsigned char **)&PTR_g_Env_00bc0128) + 0x1a)) +
             (uint)*(ushort *)(param_1 + 0x76);
    fVar47 = (float)(int)(uVar19 & ((int)uVar19 >> 0x1f ^ 0xffffffffU));
  }
  uVar15 = lift_icall((void *)(**(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) + 0x88), *(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8));
  pfVar16 = (float *)xpLibgpu_GetGuMemory(0x50);
  sVar25 = *(short *)(puVar12 + 0x20);
  sVar30 = *(short *)(puVar12 + 0x22);
  uVar21 = *(uint *)(param_1 + 0x10);
  fVar33 = *(float *)((*(unsigned char **)&PTR_g_ScrScale_00bc5fd8) + 8);
  fVar36 = *(float *)lift_load(&PTR_g_ScrScale_00bc5fd8, 0, 8);
  uVar19 = uVar21 >> 2 & 0x200 | (uVar21 >> 4 & 1) << 8;
  *(ushort *)(puVar13 + 4) = (ushort)uVar21;
  *(ushort *)(puVar13 + 0x24) = (ushort)(uVar21 >> 5) & 3;
  *(uint *)puVar13 = uVar21 >> 7 & 3;
  *(short *)(puVar13 + 6) = (short)((uVar21 & 0xf) << 6);
  puVar13[0x31] = (uVar21 & 0x3000) != 0;
  *(short *)(puVar13 + 8) = (short)uVar19;
  *(ushort *)(puVar13 + 10) = (ushort)(uVar19 >> 4) | (ushort)uVar21 & 0xf;
  fVar39 = *(float *)(param_1 + 0x14);
  fVar41 = *(float *)(param_1 + 0x18);
  fVar42 = *(float *)(param_1 + 0x24);
  fVar43 = *(float *)(param_1 + 0x28);
  fVar48 = *(float *)(param_1 + 0x34);
  fVar49 = *(float *)(param_1 + 0x38);
  fVar50 = *(float *)(param_1 + 0x44);
  fVar51 = *(float *)(param_1 + 0x48);
  fVar34 = *(float *)(param_1 + 0x1c);
  fVar44 = *(float *)(param_1 + 0x20);
  fVar38 = *(float *)(param_1 + 0x2c);
  fVar45 = *(float *)(param_1 + 0x30);
  fVar37 = *(float *)(param_1 + 0x3c);
  fVar2 = *(float *)(param_1 + 0x40);
  fVar40 = *(float *)(param_1 + 0x4c);
  fVar28 = *(float *)(param_1 + 0x50);
  fVar26 = (float)(int)sVar25;
  fVar31 = (float)(int)sVar30;
  *pfVar16 = fVar34;
  pfVar16[1] = fVar44;
  pfVar16[5] = fVar38;
  pfVar16[6] = fVar45;
  pfVar16[10] = fVar37;
  pfVar16[0xb] = fVar2;
  pfVar16[0xf] = fVar40;
  pfVar16[0x10] = fVar28;
  pfVar16[2] = fVar33 * (fVar39 + fVar26);
  pfVar16[3] = fVar36 * (fVar41 + fVar31);
  pfVar16[7] = fVar33 * (fVar42 + fVar26);
  pfVar16[8] = fVar36 * (fVar43 + fVar31);
  pfVar16[0xc] = fVar33 * (fVar48 + fVar26);
  pfVar16[0xd] = fVar36 * (fVar49 + fVar31);
  pfVar16[0x11] = fVar33 * (fVar50 + fVar26);
  pfVar16[0x12] = fVar36 * (fVar51 + fVar31);
  puVar12 = (decltype(puVar12))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
  if (*(int *)lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8) == 1) {
    if (*(int *)(param_1 + 0x70) == 2) {
      uVar24 = *(undefined4 *)(*(long *)lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8) + 0x14);
      goto LAB_004e5a10;
    }
  }
  else if (*(int *)lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8) == 2) {
    if (*(int *)(param_1 + 0x70) == 2) {
      if ((*(uint *)(param_1 + 0x78) & 1) == 0) {
        if (LIFT_DATA_PTR_BYTE(0xac4a58) == '\0') {
          plVar18 = (long *)(*(long **)puVar14);
          LIFT_DATA_PTR_BYTE(0xac4a58) = 1;
          lift_icall((void *)(*plVar18 + 0x98), plVar18,0);
          lift_icall((void *)(**(long **)puVar14 + 0x90), *(long **)puVar14,0);
          xpLibgpu_BuffersSet(3);
          fVar44 = 0.0;
          fVar45 = 0.0;
          fVar38 = (float)NEON_ucvtf(**(undefined4 **)puVar12);
          uVar19 = *(uint *)(*(long *)lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8) + 0x14);
          fVar34 = (float)NEON_ucvtf((*(undefined4 **)puVar12)[1]);
          goto LAB_004e5f50;
        }
      }
      else {
        fVar26 = (float)NEON_fminnm(fVar34,0x501502f9);
        if (fVar34 <= -1e+10) {
          fVar34 = -1e+10;
        }
        fVar31 = fVar38;
        if (fVar26 <= fVar38) {
          fVar31 = fVar26;
        }
        if (fVar38 <= fVar34) {
          fVar38 = fVar34;
        }
        fVar34 = fVar37;
        if (fVar31 <= fVar37) {
          fVar34 = fVar31;
        }
        if (fVar37 <= fVar38) {
          fVar37 = fVar38;
        }
        fVar26 = (float)NEON_fminnm(fVar44,0x501502f9);
        fVar38 = fVar40;
        if (fVar34 <= fVar40) {
          fVar38 = fVar34;
        }
        if (fVar44 <= -1e+10) {
          fVar44 = -1e+10;
        }
        if (fVar40 <= fVar37) {
          fVar40 = fVar37;
        }
        fVar34 = fVar45;
        if (fVar26 <= fVar45) {
          fVar34 = fVar26;
        }
        if (fVar45 <= fVar44) {
          fVar45 = fVar44;
        }
        fVar37 = fVar2;
        if (fVar34 <= fVar2) {
          fVar37 = fVar34;
        }
        if (fVar2 <= fVar45) {
          fVar2 = fVar45;
        }
        fVar34 = fVar28;
        if (fVar37 <= fVar28) {
          fVar34 = fVar37;
        }
        fVar38 = fVar38 + -1.0;
        if (fVar28 <= fVar2) {
          fVar28 = fVar2;
        }
        if (fVar38 <= 0.0) {
          fVar38 = 0.0;
        }
        fVar37 = (float)NEON_ucvtf(*(undefined4 *)(*(long *)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8) + 8));
        fVar44 = ((fVar47 + fVar46 + fVar38) * fVar37) / 480.0;
        fVar45 = ((fVar34 + -1.0) * fVar37) / 480.0;
        fVar38 = (((fVar40 + 1.0 + 1.0) - fVar38) * fVar37) / 480.0;
        fVar34 = (((fVar28 + 1.0 + 1.0) - (fVar34 + -1.0)) * fVar37) / 480.0;
        xpLibgpu_BuffersSet(3);
        uVar19 = *(uint *)(*(long *)lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8) + 0x14);
LAB_004e5f50:
        xpLibgpu_copyFrameBufferTextureToTexture(uVar19,fVar44,fVar45,fVar38,fVar34,fVar44,fVar45,fVar38,fVar34);
        xpLibgpu_BuffersSet(2);
      }
      uVar24 = *(undefined4 *)lift_load(&PTR_g_offscreen_cap_tex_00bc2ba0, 0, 8);
      goto LAB_004e5a10;
    }
    if (*(int *)(param_1 + 0x70) == 1) {
      uVar24 = *(undefined4 *)(*(long *)lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8) + 0xc);
      goto LAB_004e5a10;
    }
  }
  uVar24 = 0;
LAB_004e5a10:
  if (puVar13[0x22] == '\0') {
    bVar3 = *(byte *)(param_1 + 8);
    iVar1 = *(int *)(puVar13 + 0x28);
    bVar4 = *(byte *)(param_1 + 9);
    bVar5 = *(byte *)(param_1 + 10);
    *(undefined4 *)(puVar13 + 0x2c) = 0;
    uVar19 = iVar1 * (uint)bVar3;
    uVar21 = iVar1 * (uint)bVar4;
    if (uVar19 < 0x100) {
      uVar22 = 0;
    }
    else {
      uVar22 = uVar19 - 0xff;
      if (bVar3 < 0x81) {
        uVar22 = 0;
      }
      uVar19 = 0xff;
    }
    uVar23 = iVar1 * (uint)bVar5;
    if (0xff < uVar21) {
      if (0x80 < bVar4) {
        uVar22 = uVar22 | uVar21 * 0x100 - 0xff00;
      }
      uVar21 = 0xff;
    }
    if (0xff < uVar23) {
      if (0x80 < bVar5) {
        uVar22 = uVar22 | uVar23 * 0x10000 - 0xff0000;
      }
      uVar23 = 0xff;
    }
    *(uint *)(puVar13 + 0x2c) = uVar22;
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((uVar19 | uVar21 << 8 | uVar23 << 0x10) & 0xffffff | (*(int32_t *)&DAT_00bf600c) & 0xff000000);
  }
  else {
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xffffff);
  }
  FUN_004e6258((undefined8)(*(undefined2 *)(puVar13 + 0x24)), (uint)(0xff));
  uVar19 = (decltype(uVar19))lift_load(&DAT_00bf600c, 0, 8);
  glActiveTexture(0x84c0);
  glGetError();
  glBindTexture(0xde1,uVar24);
  glGetError();
  lift_icall((void *)(**(long **)puVar14 + 0xa0), *(long **)puVar14);
  lift_icall((void *)(**(long **)puVar14 + 0xa8), *(long **)puVar14);
  puVar17 = (undefined8 *)lift_icall((void *)(**(long **)puVar14 + 0x38), *(long **)puVar14);
  uVar29 = (decltype(uVar29))NEON_fmov(0xbf800000,4);
  fVar37 = lift_f32lo(*(undefined8 *)(pfVar16 + 2));
  fVar40 = lift_f32hi((uint64_t)(*(undefined8 *)(pfVar16 + 2)));
  uVar35 = (decltype(uVar35))NEON_ucvtf(**(undefined8 **)puVar12,4);
  fVar34 = lift_f32lo((uint64_t)(uVar29));
  fVar38 = lift_f32hi((uint64_t)(uVar29));
  uVar7 = (undefined1)uVar19;
  *(undefined1 *)(puVar17 + 1) = uVar7;
  uVar8 = (undefined1)(uVar19 >> 8);
  *(undefined1 *)((long)puVar17 + 9) = uVar8;
  uVar9 = (undefined1)(uVar19 >> 0x10);
  *(undefined1 *)((long)puVar17 + 10) = uVar9;
  uVar10 = (undefined1)(uVar19 >> 0x18);
  *(undefined1 *)((long)puVar17 + 0xb) = uVar10;
  *puVar17 = CONCAT44((fVar40 + fVar40) / lift_f32hi((uint64_t)(uVar35)) + fVar38,
                      (fVar37 + fVar37) / lift_f32lo((uint64_t)(uVar35)) + fVar34);
  puVar20 = (undefined8 *)(*(undefined8 **)puVar12);
  fVar37 = pfVar16[1];
  fVar40 = (float)NEON_ucvtf(*(undefined4 *)(puVar20 + 1));
  *(float *)((long)puVar17 + 0xc) = ((fVar46 + *pfVar16) * fVar40) / 480.0;
  *(float *)(puVar17 + 2) = ((fVar47 + fVar37) * fVar40) / 480.0;
  uVar29 = *(undefined8 *)(pfVar16 + 7);
  uVar35 = *puVar20;
  *(undefined1 *)((long)puVar17 + 0x1c) = uVar7;
  *(undefined1 *)((long)puVar17 + 0x1d) = uVar8;
  fVar37 = lift_f32lo((uint64_t)(uVar29));
  fVar40 = lift_f32hi((uint64_t)(uVar29));
  uVar29 = (decltype(uVar29))NEON_ucvtf(uVar35,4);
  *(undefined1 *)((long)puVar17 + 0x1e) = uVar9;
  *(undefined1 *)((long)puVar17 + 0x1f) = uVar10;
  *(ulong *)((long)puVar17 + 0x14) =
       CONCAT44((fVar40 + fVar40) / lift_f32hi((uint64_t)(uVar29)) + fVar38,
                (fVar37 + fVar37) / lift_f32lo((uint64_t)(uVar29)) + fVar34);
  fVar40 = pfVar16[6];
  fVar37 = (float)NEON_ucvtf(*(undefined4 *)(puVar20 + 1));
  *(float *)(puVar17 + 4) = ((fVar46 + pfVar16[5]) * fVar37) / 480.0;
  *(float *)((long)puVar17 + 0x24) = ((fVar47 + fVar40) * fVar37) / 480.0;
  uVar29 = *(undefined8 *)(pfVar16 + 0xc);
  uVar35 = *puVar20;
  *(undefined1 *)(puVar17 + 6) = uVar7;
  *(undefined1 *)((long)puVar17 + 0x31) = uVar8;
  fVar37 = lift_f32lo((uint64_t)(uVar29));
  fVar40 = lift_f32hi((uint64_t)(uVar29));
  uVar29 = (decltype(uVar29))NEON_ucvtf(uVar35,4);
  *(undefined1 *)((long)puVar17 + 0x32) = uVar9;
  *(undefined1 *)((long)puVar17 + 0x33) = uVar10;
  puVar17[5] = CONCAT44((fVar40 + fVar40) / lift_f32hi((uint64_t)(uVar29)) + fVar38,
                        (fVar37 + fVar37) / lift_f32lo((uint64_t)(uVar29)) + fVar34);
  fVar40 = pfVar16[0xb];
  fVar37 = (float)NEON_ucvtf(*(undefined4 *)(puVar20 + 1));
  *(float *)((long)puVar17 + 0x34) = ((fVar46 + pfVar16[10]) * fVar37) / 480.0;
  *(float *)(puVar17 + 7) = ((fVar47 + fVar40) * fVar37) / 480.0;
  uVar29 = *(undefined8 *)(pfVar16 + 0x11);
  uVar35 = *puVar20;
  *(undefined1 *)((long)puVar17 + 0x44) = uVar7;
  *(undefined1 *)((long)puVar17 + 0x45) = uVar8;
  fVar37 = lift_f32lo((uint64_t)(uVar29));
  fVar40 = lift_f32hi((uint64_t)(uVar29));
  uVar29 = (decltype(uVar29))NEON_ucvtf(uVar35,4);
  *(undefined1 *)((long)puVar17 + 0x46) = uVar9;
  *(undefined1 *)((long)puVar17 + 0x47) = uVar10;
  *(ulong *)((long)puVar17 + 0x3c) =
       CONCAT44((fVar40 + fVar40) / lift_f32hi((uint64_t)(uVar29)) + fVar38,
                (fVar37 + fVar37) / lift_f32lo((uint64_t)(uVar29)) + fVar34);
  fVar38 = pfVar16[0x10];
  fVar34 = (float)NEON_ucvtf(*(undefined4 *)(puVar20 + 1));
  *(float *)(puVar17 + 9) = ((fVar46 + pfVar16[0xf]) * fVar34) / 480.0;
  *(float *)((long)puVar17 + 0x4c) = ((fVar47 + fVar38) * fVar34) / 480.0;
  uVar27 = (decltype(uVar27))NEON_ucvtf(*(undefined4 *)puVar20);
  uVar32 = (decltype(uVar32))NEON_ucvtf(*(undefined4 *)((long)puVar20 + 4));
  FUN_004db09c((float)(uVar27), (float)(uVar32), (long)(puVar17), (uint)(4));
  lift_icall((void *)(**(long **)puVar14 + 0x50), *(long **)puVar14,uVar24);
  lift_icall((void *)(**(long **)puVar14 + 0x40), *(long **)puVar14,5,4);
  lift_icall((void *)(**(long **)puVar14 + 0x58), *(long **)puVar14);
  lift_icall((void *)(**(long **)puVar14 + 0x90), *(long **)puVar14,uVar15 & 1);
  uVar19 = uVar6 >> 2 & 0x200 | (uVar6 >> 4 & 1) << 8;
  *(uint *)puVar13 = uVar6 >> 7 & 3;
  uVar11 = uVar6 >> 5 & 3;
  *(ushort *)(puVar13 + 6) = (uVar6 & 0xf) << 6;
  *(ushort *)(puVar13 + 4) = uVar6;
  *(ushort *)(puVar13 + 0x24) = uVar11;
  *(short *)(puVar13 + 8) = (short)uVar19;
  *(ushort *)(puVar13 + 10) = (ushort)(uVar19 >> 4) | uVar6 & 0xf;
  puVar13[0x31] = (uVar6 & 0x3000) != 0;
  FUN_004e6258((undefined8)(uVar11), (uint)(0xff));
  return;
}


static lift_fn_register lift_reg_FUN_004e57a4(0x3e57a4UL, (void *)static_cast<void (*)(long)>(&FUN_004e57a4));
