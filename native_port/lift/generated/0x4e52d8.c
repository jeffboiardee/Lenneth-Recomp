#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004db09c(float param_1,float param_2,long param_3,uint param_4);
extern "C" void FUN_004e6258(undefined8 param_1,uint param_2) LIFT_C_LABEL("FUN_004e6258");
extern "C" void FUN_004e62f0(undefined2 param_1,byte param_2);
// FUN_004e52d8 @ 0x4e52d8

void FUN_004e52d8(undefined8 *param_1) LIFT_C_LABEL("FUN_004e52d8");
void FUN_004e52d8(undefined8 *param_1)

{
  int iVar1;
  undefined4 uVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  ushort uVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  undefined1 uVar13;
  undefined8 *puVar14;
  long *plVar15;
  undefined8 *puVar16;
  long lVar17;
  long lVar18;
  uint uVar19;
  uint uVar20;
  ulong uVar21;
  code *pcVar22;
  undefined8 *puVar23;
  undefined1 uVar24;
  uint uVar25;
  uint uVar26;
  float fVar27;
  float fVar28;
  float fVar29;
  undefined8 uVar30;
  float fVar31;
  undefined8 uVar32;
  undefined8 uVar33;
  undefined8 uVar34;
  undefined8 uVar35;
  undefined8 uVar36;
  undefined8 uVar37;
  
  puVar14 = (undefined8 *)xpLibgpu_GetGuMemory(0x88);
  puVar11 = (decltype(puVar11))lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8);
  uVar30 = *param_1;
  puVar14[1] = (undefined8)(param_1[1]);
  *puVar14 = (undefined8)(uVar30);
  uVar30 = param_1[6];
  uVar32 = param_1[9];
  uVar34 = param_1[8];
  uVar35 = param_1[3];
  uVar33 = param_1[2];
  uVar37 = param_1[5];
  uVar36 = param_1[4];
  puVar14[7] = (undefined8)(param_1[7]);
  puVar14[6] = (undefined8)(uVar30);
  puVar14[9] = (undefined8)(uVar32);
  puVar14[8] = (undefined8)(uVar34);
  puVar14[3] = (undefined8)(uVar35);
  puVar14[2] = (undefined8)(uVar33);
  puVar14[5] = (undefined8)(uVar37);
  puVar14[4] = (undefined8)(uVar36);
  uVar21 = param_1[0x10];
  uVar36 = param_1[0xd];
  uVar35 = param_1[0xc];
  uVar34 = param_1[0xf];
  uVar30 = param_1[0xe];
  uVar33 = param_1[0xb];
  uVar32 = param_1[10];
  puVar14[0x10] = (undefined8)(uVar21);
  uVar25 = (uint)(uVar21 >> 0x20);
  uVar19 = uVar25 & 0xffff;
  puVar14[0xd] = (undefined8)(uVar36);
  puVar14[0xc] = (undefined8)(uVar35);
  puVar14[0xf] = (undefined8)(uVar34);
  puVar14[0xe] = (undefined8)(uVar30);
  puVar14[0xb] = (undefined8)(uVar33);
  puVar14[10] = (undefined8)(uVar32);
  *(ushort *)(puVar11 + 0x24) = (ushort)(uVar19 >> 5) & 3;
  uVar6 = *(ushort *)(puVar11 + 4);
  uVar9 = (ushort)(uVar21 >> 0x20);
  *(ushort *)(puVar11 + 4) = uVar9;
  uVar20 = uVar19 >> 2 & 0x200 | (uVar19 >> 4 & 1) << 8;
  *(uint *)puVar11 = uVar19 >> 7 & 3;
  *(short *)(puVar11 + 6) = (short)((uVar25 & 0xf) << 6);
  *(short *)(puVar11 + 8) = (short)uVar20;
  *(ushort *)(puVar11 + 10) = (ushort)(uVar20 >> 4) | uVar9 & 0xf;
  puVar11[0x31] = (uVar21 >> 0x20 & 0x3000) != 0;
  glEnable(0xbe2);
  glGetError();
  if (puVar11[0x22] == '\0') {
    bVar3 = *(byte *)(puVar14 + 1);
    iVar1 = *(int *)(puVar11 + 0x28);
    bVar4 = *(byte *)((long)puVar14 + 9);
    bVar5 = *(byte *)((long)puVar14 + 10);
    *(undefined4 *)(puVar11 + 0x2c) = 0;
    uVar20 = iVar1 * (uint)bVar3;
    uVar25 = iVar1 * (uint)bVar4;
    if (uVar20 < 0x100) {
      uVar19 = 0;
    }
    else {
      uVar19 = uVar20 - 0xff;
      if (bVar3 < 0x81) {
        uVar19 = 0;
      }
      uVar20 = 0xff;
    }
    uVar26 = iVar1 * (uint)bVar5;
    if (0xff < uVar25) {
      if (0x80 < bVar4) {
        uVar19 = uVar19 | uVar25 * 0x100 - 0xff00;
      }
      uVar25 = 0xff;
    }
    if (0xff < uVar26) {
      if (0x80 < bVar5) {
        uVar19 = uVar19 | uVar26 * 0x10000 - 0xff0000;
      }
      uVar26 = 0xff;
    }
    *(uint *)(puVar11 + 0x2c) = uVar19;
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((uVar20 | uVar25 << 8 | uVar26 << 0x10) & 0xffffff | (*(int32_t *)&DAT_00bf600c) & 0xff000000);
  }
  else {
    *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xffffff);
  }
  if ((*(char *)((long)puVar14 + 0x86) == -1) || (puVar11[0x20] == '\0')) {
    FUN_004e6258((undefined8)(*(undefined2 *)(puVar11 + 0x24)), (uint)(*(undefined1 *)((long)puVar14 + 0x5c)));
  }
  else {
    FUN_004e62f0((undefined2)((long)*(char *)((long)puVar14 + 0x86)), (byte)(*(undefined1 *)((long)puVar14 + 0x5c)));
  }
  uVar20 = (decltype(uVar20))lift_load(&DAT_00bf600c, 0, 8);
  puVar12 = (decltype(puVar12))lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8);
  if ((*(byte *)((long)puVar14 + 0x5d) >> 1 & 1) == 0) {
    if ((*(byte *)((long)puVar14 + 0x5d) >> 2 & 1) == 0) {
      lVar17 = puVar14[0xd];
      if (lVar17 == 0) {
        lVar18 = puVar14[0xc];
        if (lVar18 == 0) {
          plVar15 = (long *)(*(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8));
          fVar27 = *(float *)((long)puVar14 + 0x7c);
          fVar28 = *(float *)(puVar14 + 0x10);
          uVar24 = 1;
          if (*(int *)(puVar14 + 0xe) != 5) {
            uVar24 = 2;
          }
          uVar2 = *(undefined4 *)(puVar14 + 0xf);
          pcVar22 = (code *)(*(void **)(*plVar15 + 0x28));
          uVar13 = 0;
          if (*(int *)(puVar14 + 0xe) != 4) {
            uVar13 = uVar24;
          }
        }
        else {
          plVar15 = (long *)(*(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8));
          fVar27 = *(float *)((long)puVar14 + 0x7c);
          fVar28 = *(float *)(puVar14 + 0x10);
          uVar2 = *(undefined4 *)(puVar14 + 0xf);
          uVar13 = 2;
          pcVar22 = (code *)(*(void **)(*plVar15 + 0x28));
        }
        lVar17 = 0;
      }
      else {
        plVar15 = (long *)(*(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8));
        fVar27 = *(float *)((long)puVar14 + 0x7c);
        fVar28 = *(float *)(puVar14 + 0x10);
        uVar13 = *(int *)(puVar14 + 0xe) != 4;
        uVar2 = *(undefined4 *)(puVar14 + 0xf);
        lVar18 = puVar14[0xc];
        pcVar22 = (code *)(*(void **)(*plVar15 + 0x28));
      }
      lift_fcall((unsigned long)((unsigned long)pcVar22), plVar15,lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8),uVar2,uVar13,0,lVar17,lVar18,(int)fVar27,(int)fVar28)
      ;
      goto LAB_004e55c8;
    }
    uVar2 = *(undefined4 *)(puVar14 + 0xc);
    lift_icall((void *)(**(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) + 0x20), *(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8),uVar2);
    plVar15 = (long *)(*(long **)puVar12);
  }
  else {
    plVar15 = (long *)(*(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8));
    *(undefined4 *)lift_load(&PTR_g_offscreen_capture_draw_lifetime_00bc1488, 0, 8) = 4;
    puVar10 = (decltype(puVar10))lift_load(&PTR_g_offscreen_cap_tex_00bc2ba0, 0, 8);
    lift_icall((void *)(*plVar15 + 0x20), plVar15,*(undefined4 *)lift_load(&PTR_g_offscreen_cap_tex_00bc2ba0, 0, 8));
    plVar15 = (long *)(*(long **)puVar12);
    uVar2 = *(undefined4 *)puVar10;
  }
  lift_icall((void *)(*plVar15 + 0x50), plVar15,uVar2);
LAB_004e55c8:
  puVar10 = (decltype(puVar10))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
  if ((*(byte *)((long)puVar14 + 0x5d) & 1) == 0) {
    fVar27 = (float)NEON_ucvtf(*(undefined4 *)(*(long *)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8) + 8));
    fVar27 = fVar27 / 480.0;
    *(ulong *)((long)puVar14 + 0x14) =
         CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)((long)puVar14 + 0x14))) * fVar27,
                  lift_f32lo(*(undefined8 *)((long)puVar14 + 0x14)) * fVar27);
    puVar14[5] = (undefined8)(CONCAT44(lift_f32hi((uint64_t)(puVar14[5])) * fVar27,(float)puVar14[5] * fVar27));
    *(ulong *)((long)puVar14 + 0x3c) =
         CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)((long)puVar14 + 0x3c))) * fVar27,
                  lift_f32lo(*(undefined8 *)((long)puVar14 + 0x3c)) * fVar27);
    puVar14[10] = CONCAT44(lift_f32hi((uint64_t)(puVar14[10])) * fVar27,(float)puVar14[10] * fVar27)
    ;
  }
  puVar16 = (undefined8 *)lift_icall((void *)(**(long **)puVar12 + 0x38), *(long **)puVar12);
  uVar30 = (decltype(uVar30))NEON_fmov(0xbf800000,4);
  fVar27 = lift_f32lo(*(undefined8 *)((long)puVar14 + 0x14));
  fVar28 = lift_f32hi((uint64_t)(*(undefined8 *)((long)puVar14 + 0x14)));
  uVar34 = (decltype(uVar34))NEON_ucvtf(**(undefined8 **)puVar10,4);
  fVar29 = lift_f32lo((uint64_t)(uVar30));
  fVar31 = lift_f32hi((uint64_t)(uVar30));
  uVar24 = (undefined1)uVar20;
  *(undefined1 *)(puVar16 + 1) = uVar24;
  uVar13 = (undefined1)(uVar20 >> 8);
  *(undefined1 *)((long)puVar16 + 9) = uVar13;
  uVar7 = (undefined1)(uVar20 >> 0x10);
  *(undefined1 *)((long)puVar16 + 10) = uVar7;
  uVar8 = (undefined1)(uVar20 >> 0x18);
  *(undefined1 *)((long)puVar16 + 0xb) = uVar8;
  *puVar16 = CONCAT44((fVar28 + fVar28) / lift_f32hi((uint64_t)(uVar34)) + fVar31,
                      (fVar27 + fVar27) / lift_f32lo((uint64_t)(uVar34)) + fVar29);
  *(undefined8 *)((long)puVar16 + 0xc) = *(undefined8 *)((long)puVar14 + 0xc);
  puVar23 = (undefined8 *)(*(undefined8 **)puVar10);
  uVar30 = *puVar23;
  fVar27 = (float)puVar14[5];
  fVar28 = lift_f32hi((uint64_t)(puVar14[5]));
  *(undefined1 *)((long)puVar16 + 0x1c) = uVar24;
  *(undefined1 *)((long)puVar16 + 0x1d) = uVar13;
  uVar30 = (decltype(uVar30))NEON_ucvtf(uVar30,4);
  *(undefined1 *)((long)puVar16 + 0x1e) = uVar7;
  *(undefined1 *)((long)puVar16 + 0x1f) = uVar8;
  *(ulong *)((long)puVar16 + 0x14) =
       CONCAT44((fVar28 + fVar28) / lift_f32hi((uint64_t)(uVar30)) + fVar31,
                (fVar27 + fVar27) / lift_f32lo((uint64_t)(uVar30)) + fVar29);
  puVar16[4] = (undefined8)(puVar14[4]);
  uVar30 = *(undefined8 *)((long)puVar14 + 0x3c);
  uVar34 = *puVar23;
  *(undefined1 *)(puVar16 + 6) = uVar24;
  *(undefined1 *)((long)puVar16 + 0x31) = uVar13;
  fVar27 = lift_f32lo((uint64_t)(uVar30));
  fVar28 = lift_f32hi((uint64_t)(uVar30));
  uVar30 = (decltype(uVar30))NEON_ucvtf(uVar34,4);
  *(undefined1 *)((long)puVar16 + 0x32) = uVar7;
  *(undefined1 *)((long)puVar16 + 0x33) = uVar8;
  puVar16[5] = CONCAT44((fVar28 + fVar28) / lift_f32hi((uint64_t)(uVar30)) + fVar31,
                        (fVar27 + fVar27) / lift_f32lo((uint64_t)(uVar30)) + fVar29);
  *(undefined8 *)((long)puVar16 + 0x34) = *(undefined8 *)((long)puVar14 + 0x34);
  uVar30 = puVar14[10];
  uVar34 = *puVar23;
  *(undefined1 *)((long)puVar16 + 0x44) = uVar24;
  *(undefined1 *)((long)puVar16 + 0x45) = uVar13;
  fVar27 = lift_f32lo((uint64_t)(uVar30));
  fVar28 = lift_f32hi((uint64_t)(uVar30));
  uVar30 = (decltype(uVar30))NEON_ucvtf(uVar34,4);
  *(undefined1 *)((long)puVar16 + 0x46) = uVar7;
  *(undefined1 *)((long)puVar16 + 0x47) = uVar8;
  *(ulong *)((long)puVar16 + 0x3c) =
       CONCAT44((fVar28 + fVar28) / lift_f32hi((uint64_t)(uVar30)) + fVar31,
                (fVar27 + fVar27) / lift_f32lo((uint64_t)(uVar30)) + fVar29);
  puVar16[9] = (undefined8)(puVar14[9]);
  FUN_004db09c((float)(*(undefined4 *)((long)puVar14 + 0x7c)), (float)(*(undefined4 *)(puVar14 + 0x10)), (long)(puVar16), (uint)(4));
  lift_icall((void *)(**(long **)puVar12 + 0x40), *(long **)puVar12,5,4);
  uVar20 = uVar6 >> 2 & 0x200 | (uVar6 >> 4 & 1) << 8;
  *(uint *)puVar11 = uVar6 >> 7 & 3;
  uVar9 = uVar6 >> 5 & 3;
  *(ushort *)(puVar11 + 6) = (uVar6 & 0xf) << 6;
  *(ushort *)(puVar11 + 4) = uVar6;
  *(ushort *)(puVar11 + 0x24) = uVar9;
  *(short *)(puVar11 + 8) = (short)uVar20;
  *(ushort *)(puVar11 + 10) = (ushort)(uVar20 >> 4) | uVar6 & 0xf;
  puVar11[0x31] = (uVar6 & 0x3000) != 0;
  FUN_004e6258((undefined8)(uVar9), (uint)(0xff));
  return;
}


static lift_fn_register lift_reg_FUN_004e52d8(0x3e52d8UL, (void *)static_cast<void (*)(undefined8 *)>(&FUN_004e52d8));
