#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004e6258(undefined8 param_1,uint param_2) LIFT_C_LABEL("FUN_004e6258");
// FUN_004e4170 @ 0x4e4170

void FUN_004e4170(long param_1,undefined8 *param_2) LIFT_C_LABEL("FUN_004e4170");
void FUN_004e4170(long param_1,undefined8 *param_2)

{
  uint uVar1;
  uint uVar2;
  ushort uVar3;
  uint uVar4;
  undefined *puVar5;
  undefined *puVar6;
  long *plVar7;
  undefined8 *puVar8;
  ulong uVar9;
  void *pvVar10;
  undefined2 uVar11;
  int iVar12;
  undefined8 *puVar13;
  code *pcVar14;
  undefined2 uVar15;
  undefined8 uVar16;
  float fVar17;
  float fVar18;
  undefined8 uVar19;
  float fVar20;
  float fVar21;
  undefined8 uVar22;
  
  puVar5 = (decltype(puVar5))lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8);
  uVar2 = *(uint *)(param_1 + 0x10);
  *(uint *)lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8) = uVar2 >> 7 & 3;
  *(short *)(puVar5 + 6) = (short)((uVar2 & 0xf) << 6);
  uVar1 = uVar2 >> 2 & 0x200 | (uVar2 >> 4 & 1) << 8;
  puVar5[0x31] = (uVar2 & 0x3000) != 0;
  *(ushort *)(puVar5 + 4) = (ushort)uVar2;
  uVar4 = uVar2 >> 5 & 3;
  *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xffffff);
  *(short *)(puVar5 + 0x24) = (short)uVar4;
  *(short *)(puVar5 + 8) = (short)uVar1;
  *(ushort *)(puVar5 + 10) = (ushort)(uVar1 >> 4) | (ushort)uVar2 & 0xf;
  FUN_004e6258((undefined8)(uVar4), (uint)(*(undefined1 *)(param_1 + 0x27)));
  puVar6 = (decltype(puVar6))lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8);
  uVar3 = *(ushort *)(param_1 + 0xc);
  if (uVar3 == 0) {
    pvVar10 = (void *)(ulong)*(uint *)puVar5;
    uVar9 = lift_icall((void *)(**(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) + 0x28), *(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8),puVar5,*(undefined2 *)(param_1 + 0xe),
                       pvVar10,0,0,0,0x100,0x100);
    subGuDrawArray(3,0x80011e,3,pvVar10,param_2);
    if ((((uVar9 & 1) != 0) && (*(short *)(puVar5 + 0x24) != 0)) && (puVar5[0x20] != '\0')) {
      uVar15 = *(undefined2 *)(param_1 + 0xe);
      glEnable(0xbe2);
      glGetError();
      pvVar10 = (void *)(ulong)*(uint *)puVar5;
      lift_icall((void *)(**(long **)puVar6 + 0x28), *(long **)puVar6,puVar5,uVar15,pvVar10,1,0,0,0x100,0x100);
      uVar1 = (decltype(uVar1))lift_load(&DAT_00bf600c, 0, 8);
      *(uint32_t *)&DAT_00bf600c = (uint32_t)((*(int32_t *)&DAT_00bf600c) | 0xff000000);
      subGuDrawArray(3,0x80011e,3,pvVar10,param_2);
      *(uint32_t *)&DAT_00bf600c = (uint32_t)(CONCAT13((char)(uVar1 >> 0x18),(undefined3)(*(int32_t *)&DAT_00bf600c)));
    }
    return;
  }
  if ((uVar3 >> 6 & 1) == 0) {
    if ((uVar3 >> 7 & 1) == 0) goto LAB_004e4394;
    iVar12 = *(int *)(param_1 + 0x50);
    plVar7 = (long *)(*(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8));
    if (iVar12 != 0) {
      lift_icall((void *)(*plVar7 + 0x20), plVar7,iVar12);
      lift_icall((void *)(**(long **)puVar6 + 0x50), *(long **)puVar6,iVar12);
      goto LAB_004e4394;
    }
    uVar15 = 0x100;
    uVar9 = 0xffffffff;
    pcVar14 = (code *)(*(void **)(*plVar7 + 0x28));
    iVar12 = 2;
    uVar11 = 0x100;
    uVar19 = 0;
    uVar16 = 0;
  }
  else {
    iVar12 = *(int *)puVar5;
    if ((iVar12 == 1) && (iVar12 = 4, (uVar3 & 4) == 0)) {
      iVar12 = 1;
    }
    plVar7 = (long *)(*(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8));
    uVar15 = *(undefined2 *)(param_1 + 0x4e);
    uVar9 = (ulong)*(ushort *)(param_1 + 0xe);
    uVar16 = *(undefined8 *)(param_1 + 0x50);
    uVar19 = *(undefined8 *)(param_1 + 0x58);
    uVar11 = *(undefined2 *)(param_1 + 0x4c);
    pcVar14 = (code *)(*(void **)(*plVar7 + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar14), plVar7,lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8),uVar9,iVar12,0,uVar19,uVar16,uVar11,uVar15);
LAB_004e4394:
  puVar8 = (undefined8 *)lift_icall((void *)(**(long **)puVar6 + 0x38), *(long **)puVar6);
  uVar2 = (decltype(uVar2))lift_load(&DAT_00bf600c, 0, 8);
  puVar5 = (decltype(puVar5))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
  uVar19 = (decltype(uVar19))NEON_fmov(0xbf800000,4);
  fVar18 = lift_f32lo(*(undefined8 *)((long)param_2 + 0xc));
  fVar21 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_2 + 0xc)));
  uVar16 = (decltype(uVar16))NEON_ucvtf(**(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8),4);
  fVar17 = lift_f32lo((uint64_t)(uVar19));
  fVar20 = lift_f32hi((uint64_t)(uVar19));
  *puVar8 = CONCAT44((fVar21 + fVar21) / lift_f32hi((uint64_t)(uVar16)) + fVar20,
                     (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar16)) + fVar17);
  uVar1 = *(uint *)(param_2 + 1);
  uVar2 = uVar2 >> 0x18;
  *(char *)(puVar8 + 1) = (char)uVar1;
  *(char *)((long)puVar8 + 9) = (char)(uVar1 >> 8);
  *(char *)((long)puVar8 + 10) = (char)(uVar1 >> 0x10);
  *(char *)((long)puVar8 + 0xb) = (char)((ulong)((uVar1 >> 0x18) * uVar2) / 0xff);
  *(undefined8 *)((long)puVar8 + 0xc) = *param_2;
  puVar13 = (undefined8 *)(*(undefined8 **)puVar5);
  fVar18 = (float)param_2[5];
  fVar21 = lift_f32hi((uint64_t)(param_2[5]));
  uVar16 = (decltype(uVar16))NEON_ucvtf(*puVar13,4);
  *(ulong *)((long)puVar8 + 0x14) =
       CONCAT44((fVar21 + fVar21) / lift_f32hi((uint64_t)(uVar16)) + fVar20,
                (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar16)) + fVar17);
  uVar1 = *(uint *)((long)param_2 + 0x24);
  *(char *)((long)puVar8 + 0x1c) = (char)uVar1;
  *(char *)((long)puVar8 + 0x1d) = (char)(uVar1 >> 8);
  *(char *)((long)puVar8 + 0x1e) = (char)(uVar1 >> 0x10);
  *(char *)((long)puVar8 + 0x1f) = (char)((ulong)((uVar1 >> 0x18) * uVar2) / 0xff);
  uVar16 = *(undefined8 *)((long)param_2 + 0x1c);
  puVar8[4] = (undefined8)(uVar16);
  fVar18 = lift_f32lo(*(undefined8 *)((long)param_2 + 0x44));
  fVar21 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_2 + 0x44)));
  uVar19 = (decltype(uVar19))NEON_ucvtf(*puVar13,4);
  puVar8[5] = CONCAT44((fVar21 + fVar21) / lift_f32hi((uint64_t)(uVar19)) + fVar20,
                       (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar19)) + fVar17);
  uVar1 = *(uint *)(param_2 + 8);
  *(char *)(puVar8 + 6) = (char)uVar1;
  *(char *)((long)puVar8 + 0x31) = (char)(uVar1 >> 8);
  *(char *)((long)puVar8 + 0x32) = (char)(uVar1 >> 0x10);
  *(char *)((long)puVar8 + 0x33) = (char)((ulong)((uVar1 >> 0x18) * uVar2) / 0xff);
  uVar19 = param_2[7];
  *(undefined8 *)((long)puVar8 + 0x34) = uVar19;
  uVar22 = (decltype(uVar22))NEON_ucvtf((ulong)CONCAT24(*(undefined2 *)(param_1 + 0x4e),
                                      (uint)*(ushort *)(param_1 + 0x4c)),4);
  fVar17 = lift_f32lo((uint64_t)(uVar22));
  fVar18 = 0.5 / fVar17;
  fVar20 = lift_f32hi((uint64_t)(uVar22));
  fVar21 = 0.5 / fVar20;
  *(ulong *)((long)puVar8 + 0xc) =
       CONCAT44(fVar21 + lift_f32hi((uint64_t)(*(undefined8 *)((long)puVar8 + 0xc))) / fVar20,
                fVar18 + lift_f32lo(*(undefined8 *)((long)puVar8 + 0xc)) / fVar17);
  puVar8[4] = CONCAT44(fVar21 + lift_f32hi((uint64_t)(uVar16)) / fVar20,
                       fVar18 + lift_f32lo((uint64_t)(uVar16)) / fVar17);
  *(ulong *)((long)puVar8 + 0x34) =
       CONCAT44(fVar21 + lift_f32hi((uint64_t)(uVar19)) / fVar20,fVar18 + lift_f32lo((uint64_t)(uVar19)) / fVar17);
                    /* WARNING: Could not recover jumptable at 0x004e4524. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(**(long **)puVar6 + 0x40), *(long **)puVar6,5,3);
  return;
}


static lift_fn_register lift_reg_FUN_004e4170(0x3e4170UL, (void *)static_cast<void (*)(long, undefined8 *)>(&FUN_004e4170));
