#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004db09c(float param_1,float param_2,long param_3,uint param_4);
extern "C" void FUN_004e6258(undefined8 param_1,uint param_2) LIFT_C_LABEL("FUN_004e6258");
// FUN_004e4558 @ 0x4e4558

void FUN_004e4558(long param_1,undefined8 *param_2) LIFT_C_LABEL("FUN_004e4558");
void FUN_004e4558(long param_1,undefined8 *param_2)

{
  uint uVar1;
  uint uVar2;
  short sVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  undefined *puVar8;
  undefined *puVar9;
  long *plVar10;
  undefined8 *puVar11;
  ulong uVar12;
  void *pvVar13;
  undefined2 uVar14;
  int iVar15;
  code *pcVar16;
  undefined2 uVar17;
  undefined8 *puVar18;
  float fVar19;
  undefined4 uVar20;
  undefined8 uVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  undefined4 uVar25;
  float fVar26;
  float fVar27;
  undefined8 uVar28;
  
  puVar8 = (decltype(puVar8))lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8);
  uVar2 = *(uint *)(param_1 + 0x10);
  *(uint *)lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8) = uVar2 >> 7 & 3;
  *(short *)(puVar8 + 6) = (short)((uVar2 & 0xf) << 6);
  uVar1 = uVar2 >> 2 & 0x200 | (uVar2 >> 4 & 1) << 8;
  puVar8[0x31] = (uVar2 & 0x3000) != 0;
  *(ushort *)(puVar8 + 4) = (ushort)uVar2;
  uVar5 = uVar2 >> 5 & 3;
  *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xffffff);
  *(short *)(puVar8 + 0x24) = (short)uVar5;
  *(short *)(puVar8 + 8) = (short)uVar1;
  *(ushort *)(puVar8 + 10) = (ushort)(uVar1 >> 4) | (ushort)uVar2 & 0xf;
  sVar3 = *(short *)(param_1 + 0xc);
  FUN_004e6258((undefined8)(uVar5), (uint)(*(undefined1 *)(param_1 + 0x27)));
  uVar1 = (decltype(uVar1))lift_load(&DAT_00bf600c, 0, 8);
  puVar9 = (decltype(puVar9))lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8);
  if (sVar3 == 0) {
    pvVar13 = (void *)(ulong)*(uint *)puVar8;
    uVar12 = lift_icall((void *)(**(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) + 0x28), *(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8),puVar8,*(undefined2 *)(param_1 + 0xe),
                        pvVar13,0,0,0,0x100,0x100);
    subGuDrawArray(4,0x80011e,4,pvVar13,param_2);
    if ((((uVar12 & 1) != 0) && (*(short *)(puVar8 + 0x24) != 0)) && (puVar8[0x20] != '\0')) {
      uVar17 = *(undefined2 *)(param_1 + 0xe);
      glEnable(0xbe2);
      glGetError();
      pvVar13 = (void *)(ulong)*(uint *)puVar8;
      lift_icall((void *)(**(long **)puVar9 + 0x28), *(long **)puVar9,puVar8,uVar17,pvVar13,1,0,0,0x100,0x100);
      uVar1 = (decltype(uVar1))lift_load(&DAT_00bf600c, 0, 8);
      *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xff000000);
      subGuDrawArray(4,0x80011e,4,pvVar13,param_2);
      *(uint32_t *)&DAT_00bf600c = (uint32_t)(CONCAT13((char)(uVar1 >> 0x18),(undefined3)(*(int32_t *)&DAT_00bf600c)));
    }
    return;
  }
  uVar4 = *(ushort *)(param_1 + 0xc);
  if ((uVar4 >> 6 & 1) == 0) {
    if ((uVar4 >> 7 & 1) == 0) goto LAB_004e4784;
    iVar15 = *(int *)(param_1 + 0x68);
    plVar10 = (long *)(*(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8));
    if (iVar15 != 0) {
      lift_icall((void *)(*plVar10 + 0x20), plVar10,iVar15);
      lift_icall((void *)(**(long **)puVar9 + 0x50), *(long **)puVar9,iVar15);
      goto LAB_004e4784;
    }
    uVar17 = 0x100;
    uVar12 = 0xffffffff;
    pcVar16 = (code *)(*(void **)(*plVar10 + 0x28));
    iVar15 = 2;
    uVar14 = 0x100;
    uVar28 = 0;
    uVar21 = 0;
  }
  else {
    iVar15 = *(int *)puVar8;
    if ((iVar15 == 1) && (iVar15 = 4, (uVar4 & 4) == 0)) {
      iVar15 = 1;
    }
    plVar10 = (long *)(*(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8));
    uVar17 = *(undefined2 *)(param_1 + 0x62);
    uVar12 = (ulong)*(ushort *)(param_1 + 0xe);
    uVar21 = *(undefined8 *)(param_1 + 0x68);
    uVar28 = *(undefined8 *)(param_1 + 0x70);
    uVar14 = *(undefined2 *)(param_1 + 0x60);
    pcVar16 = (code *)(*(void **)(*plVar10 + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar16), plVar10,lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8),uVar12,iVar15,0,uVar28,uVar21,uVar14,uVar17);
LAB_004e4784:
  puVar11 = (undefined8 *)lift_icall((void *)(**(long **)puVar9 + 0x38), *(long **)puVar9);
  puVar8 = (decltype(puVar8))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
  uVar21 = (decltype(uVar21))NEON_fmov(0xbf800000,4);
  uVar2 = uVar1 & 0xff;
  fVar23 = lift_f32lo(*(undefined8 *)((long)param_2 + 0xc));
  fVar26 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_2 + 0xc)));
  uVar6 = uVar1 >> 8 & 0xff;
  uVar7 = uVar1 >> 0x10 & 0xff;
  uVar1 = uVar1 >> 0x18;
  uVar28 = (decltype(uVar28))NEON_ucvtf(**(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8),4);
  fVar19 = lift_f32lo((uint64_t)(uVar21));
  fVar22 = lift_f32hi((uint64_t)(uVar21));
  *puVar11 = CONCAT44((fVar26 + fVar26) / lift_f32hi((uint64_t)(uVar28)) + fVar22,
                      (fVar23 + fVar23) / lift_f32lo((uint64_t)(uVar28)) + fVar19);
  uVar5 = *(uint *)(param_2 + 1);
  *(char *)(puVar11 + 1) = (char)((ulong)((uVar5 & 0xff) * uVar2) / 0xff);
  *(char *)((long)puVar11 + 9) = (char)((ulong)((uVar5 >> 8 & 0xff) * uVar6) / 0xff);
  *(char *)((long)puVar11 + 10) = (char)((ulong)((uVar5 >> 0x10 & 0xff) * uVar7) / 0xff);
  *(char *)((long)puVar11 + 0xb) = (char)((ulong)((uVar5 >> 0x18) * uVar1) / 0xff);
  *(undefined8 *)((long)puVar11 + 0xc) = *param_2;
  puVar18 = (undefined8 *)(*(undefined8 **)puVar8);
  fVar23 = (float)param_2[5];
  fVar26 = lift_f32hi((uint64_t)(param_2[5]));
  uVar21 = (decltype(uVar21))NEON_ucvtf(*puVar18,4);
  *(ulong *)((long)puVar11 + 0x14) =
       CONCAT44((fVar26 + fVar26) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                (fVar23 + fVar23) / lift_f32lo((uint64_t)(uVar21)) + fVar19);
  uVar5 = *(uint *)((long)param_2 + 0x24);
  *(char *)((long)puVar11 + 0x1c) = (char)((ulong)((uVar5 & 0xff) * uVar2) / 0xff);
  *(char *)((long)puVar11 + 0x1d) = (char)((ulong)((uVar5 >> 8 & 0xff) * uVar6) / 0xff);
  *(char *)((long)puVar11 + 0x1e) = (char)((ulong)((uVar5 >> 0x10 & 0xff) * uVar7) / 0xff);
  *(char *)((long)puVar11 + 0x1f) = (char)((ulong)((uVar5 >> 0x18) * uVar1) / 0xff);
  puVar11[4] = (undefined8)(*(undefined8 *)((long)param_2 + 0x1c));
  fVar23 = lift_f32lo(*(undefined8 *)((long)param_2 + 0x44));
  fVar26 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_2 + 0x44)));
  uVar21 = (decltype(uVar21))NEON_ucvtf(*puVar18,4);
  puVar11[5] = CONCAT44((fVar26 + fVar26) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                        (fVar23 + fVar23) / lift_f32lo((uint64_t)(uVar21)) + fVar19);
  uVar5 = *(uint *)(param_2 + 8);
  *(char *)(puVar11 + 6) = (char)((ulong)((uVar5 & 0xff) * uVar2) / 0xff);
  *(char *)((long)puVar11 + 0x31) = (char)((ulong)((uVar5 >> 8 & 0xff) * uVar6) / 0xff);
  *(char *)((long)puVar11 + 0x32) = (char)((ulong)((uVar5 >> 0x10 & 0xff) * uVar7) / 0xff);
  *(char *)((long)puVar11 + 0x33) = (char)((ulong)((uVar5 >> 0x18) * uVar1) / 0xff);
  fVar23 = *(float *)(param_2 + 7);
  fVar26 = *(float *)((long)param_2 + 0x3c);
  *(float *)((long)puVar11 + 0x34) = fVar23;
  *(float *)(puVar11 + 7) = fVar26;
  fVar24 = (float)param_2[0xc];
  fVar27 = lift_f32hi((uint64_t)(param_2[0xc]));
  uVar21 = (decltype(uVar21))NEON_ucvtf(*puVar18,4);
  *(ulong *)((long)puVar11 + 0x3c) =
       CONCAT44((fVar27 + fVar27) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                (fVar24 + fVar24) / lift_f32lo((uint64_t)(uVar21)) + fVar19);
  uVar5 = *(uint *)((long)param_2 + 0x5c);
  *(char *)((long)puVar11 + 0x44) = (char)((ulong)((uVar5 & 0xff) * uVar2) / 0xff);
  *(char *)((long)puVar11 + 0x45) = (char)((ulong)((uVar5 >> 8 & 0xff) * uVar6) / 0xff);
  *(char *)((long)puVar11 + 0x46) = (char)((ulong)((uVar5 >> 0x10 & 0xff) * uVar7) / 0xff);
  *(char *)((long)puVar11 + 0x47) = (char)((ulong)((uVar5 >> 0x18) * uVar1) / 0xff);
  fVar19 = *(float *)((long)param_2 + 0x54);
  fVar22 = *(float *)(param_2 + 0xb);
  *(float *)(puVar11 + 9) = fVar19;
  *(float *)((long)puVar11 + 0x4c) = fVar22;
  if ((uVar4 >> 4 & 1) == 0) {
    uVar20 = (decltype(uVar20))NEON_ucvtf((uint)*(ushort *)(param_1 + 0x60));
    uVar25 = (decltype(uVar25))NEON_ucvtf((uint)*(ushort *)(param_1 + 0x62));
    FUN_004db09c((float)(uVar20), (float)(uVar25), (long)(puVar11), (uint)(4));
  }
  else {
    *(float *)((long)puVar11 + 0xc) =
         0.5 / (float)*(ushort *)(param_1 + 0x60) +
         *(float *)((long)puVar11 + 0xc) / (float)*(ushort *)(param_1 + 0x60);
    *(float *)(puVar11 + 2) =
         0.5 / (float)*(ushort *)(param_1 + 0x62) +
         *(float *)(puVar11 + 2) / (float)*(ushort *)(param_1 + 0x62);
    *(float *)(puVar11 + 4) =
         0.5 / (float)*(ushort *)(param_1 + 0x60) +
         *(float *)(puVar11 + 4) / (float)*(ushort *)(param_1 + 0x60);
    *(float *)((long)puVar11 + 0x24) =
         0.5 / (float)*(ushort *)(param_1 + 0x62) +
         *(float *)((long)puVar11 + 0x24) / (float)*(ushort *)(param_1 + 0x62);
    *(float *)((long)puVar11 + 0x34) =
         0.5 / (float)*(ushort *)(param_1 + 0x60) + fVar23 / (float)*(ushort *)(param_1 + 0x60);
    *(float *)(puVar11 + 7) =
         0.5 / (float)*(ushort *)(param_1 + 0x62) + fVar26 / (float)*(ushort *)(param_1 + 0x62);
    *(float *)(puVar11 + 9) =
         0.5 / (float)*(ushort *)(param_1 + 0x60) + fVar19 / (float)*(ushort *)(param_1 + 0x60);
    *(float *)((long)puVar11 + 0x4c) =
         0.5 / (float)*(ushort *)(param_1 + 0x62) + fVar22 / (float)*(ushort *)(param_1 + 0x62);
  }
                    /* WARNING: Could not recover jumptable at 0x004e4b24. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(**(long **)puVar9 + 0x40), *(long **)puVar9,5,4);
  return;
}


static lift_fn_register lift_reg_FUN_004e4558(0x3e4558UL, (void *)static_cast<void (*)(long, undefined8 *)>(&FUN_004e4558));
