#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// subGuMDrawArray @ 0x4db254

/* subGuMDrawArray(int, int, int, void const*, void const*) */

void subGuMDrawArray(int param_1,int param_2,int param_3,void *param_4,void *param_5)

{
  undefined1 uVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined8 *puVar4;
  long *plVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  undefined8 *puVar9;
  long lVar10;
  undefined4 uVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  undefined8 uVar15;
  float fVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  
  uVar11 = (decltype(uVar11))lift_load(&DAT_00bf600c, 0, 8);
  puVar3 = (decltype(puVar3))lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8);
  if ((param_2 & 3U) != 0) goto LAB_004db544;
  lift_icall((void *)(**(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) + 0x30), *(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8),lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8));
  puVar4 = (undefined8 *)lift_icall((void *)(**(long **)puVar3 + 0x38), *(long **)puVar3);
  puVar2 = (decltype(puVar2))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
  uVar1 = (undefined1)uVar11;
  uVar6 = (undefined1)((uint)uVar11 >> 8);
  uVar7 = (undefined1)((uint)uVar11 >> 0x10);
  uVar8 = (undefined1)((uint)uVar11 >> 0x18);
  if (param_1 == 4) {
    if ((param_2 != 0x800100) || (param_3 != 4)) goto LAB_004db544;
    uVar15 = (decltype(uVar15))NEON_fmov(0xbf800000,4);
    fVar12 = lift_f32lo(*(undefined8 *)param_5);
    fVar13 = lift_f32hi((uint64_t)(*(undefined8 *)param_5));
    uVar17 = **(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
    *(undefined1 *)(puVar4 + 1) = uVar1;
    *(undefined1 *)((long)puVar4 + 9) = uVar6;
    *(undefined1 *)((long)puVar4 + 10) = uVar7;
    uVar17 = (decltype(uVar17))NEON_ucvtf(uVar17,4);
    fVar14 = lift_f32lo((uint64_t)(uVar15));
    fVar16 = lift_f32hi((uint64_t)(uVar15));
    *(undefined1 *)((long)puVar4 + 0xb) = uVar8;
    *puVar4 = CONCAT44((fVar13 + fVar13) / lift_f32hi((uint64_t)(uVar17)) + fVar16,
                       (fVar12 + fVar12) / lift_f32lo((uint64_t)(uVar17)) + fVar14);
    puVar9 = (undefined8 *)(*(undefined8 **)puVar2);
    uVar15 = 5;
    uVar17 = *puVar9;
    fVar12 = lift_f32lo(*(undefined8 *)((long)param_5 + 0xc));
    fVar13 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0xc)));
    *(undefined1 *)((long)puVar4 + 0x1c) = uVar1;
    *(undefined1 *)((long)puVar4 + 0x1d) = uVar6;
    uVar17 = (decltype(uVar17))NEON_ucvtf(uVar17,4);
    *(undefined1 *)((long)puVar4 + 0x1e) = uVar7;
    *(undefined1 *)((long)puVar4 + 0x1f) = uVar8;
    *(ulong *)((long)puVar4 + 0x14) =
         CONCAT44((fVar13 + fVar13) / lift_f32hi((uint64_t)(uVar17)) + fVar16,
                  (fVar12 + fVar12) / lift_f32lo((uint64_t)(uVar17)) + fVar14);
    uVar17 = *(undefined8 *)((long)param_5 + 0x18);
    uVar18 = *puVar9;
    *(undefined1 *)(puVar4 + 6) = uVar1;
    *(undefined1 *)((long)puVar4 + 0x31) = uVar6;
    fVar12 = lift_f32lo((uint64_t)(uVar17));
    fVar13 = lift_f32hi((uint64_t)(uVar17));
    uVar17 = (decltype(uVar17))NEON_ucvtf(uVar18,4);
    *(undefined1 *)((long)puVar4 + 0x32) = uVar7;
    *(undefined1 *)((long)puVar4 + 0x33) = uVar8;
    puVar4[5] = CONCAT44((fVar13 + fVar13) / lift_f32hi((uint64_t)(uVar17)) + fVar16,
                         (fVar12 + fVar12) / lift_f32lo((uint64_t)(uVar17)) + fVar14);
    lVar10 = 3;
    fVar12 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x24));
    fVar13 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x24)));
    uVar17 = (decltype(uVar17))NEON_ucvtf(*puVar9,4);
    *(ulong *)((long)puVar4 + 0x3c) =
         CONCAT44((fVar13 + fVar13) / lift_f32hi((uint64_t)(uVar17)) + fVar16,
                  (fVar12 + fVar12) / lift_f32lo((uint64_t)(uVar17)) + fVar14);
LAB_004db508:
    *(char *)((long)puVar4 + lVar10 * 0x14 + 8) = (char)uVar11;
    *(undefined1 *)((long)puVar4 + lVar10 * 0x14 + 9) = uVar6;
    *(undefined1 *)((long)puVar4 + lVar10 * 0x14 + 10) = uVar7;
    *(undefined1 *)((long)puVar4 + lVar10 * 0x14 + 0xb) = uVar8;
  }
  else {
    if (param_1 == 3) {
      if ((param_2 == 0x800100) && (param_3 == 3)) {
        uVar15 = (decltype(uVar15))NEON_fmov(0xbf800000,4);
        fVar12 = lift_f32lo(*(undefined8 *)param_5);
        fVar13 = lift_f32hi((uint64_t)(*(undefined8 *)param_5));
        uVar17 = **(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
        *(undefined1 *)(puVar4 + 1) = uVar1;
        *(undefined1 *)((long)puVar4 + 9) = uVar6;
        *(undefined1 *)((long)puVar4 + 10) = uVar7;
        uVar17 = (decltype(uVar17))NEON_ucvtf(uVar17,4);
        fVar14 = lift_f32lo((uint64_t)(uVar15));
        fVar16 = lift_f32hi((uint64_t)(uVar15));
        *(undefined1 *)((long)puVar4 + 0xb) = uVar8;
        *puVar4 = CONCAT44((fVar13 + fVar13) / lift_f32hi((uint64_t)(uVar17)) + fVar16,
                           (fVar12 + fVar12) / lift_f32lo((uint64_t)(uVar17)) + fVar14);
        puVar9 = (undefined8 *)(*(undefined8 **)puVar2);
        uVar15 = 4;
        uVar17 = *puVar9;
        fVar12 = lift_f32lo(*(undefined8 *)((long)param_5 + 0xc));
        fVar13 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0xc)));
        *(undefined1 *)((long)puVar4 + 0x1c) = uVar1;
        *(undefined1 *)((long)puVar4 + 0x1d) = uVar6;
        uVar17 = (decltype(uVar17))NEON_ucvtf(uVar17,4);
        *(undefined1 *)((long)puVar4 + 0x1e) = uVar7;
        *(undefined1 *)((long)puVar4 + 0x1f) = uVar8;
        *(ulong *)((long)puVar4 + 0x14) =
             CONCAT44((fVar13 + fVar13) / lift_f32hi((uint64_t)(uVar17)) + fVar16,
                      (fVar12 + fVar12) / lift_f32lo((uint64_t)(uVar17)) + fVar14);
        lVar10 = 2;
        fVar12 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x18));
        fVar13 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x18)));
        uVar17 = (decltype(uVar17))NEON_ucvtf(*puVar9,4);
        puVar4[5] = CONCAT44((fVar13 + fVar13) / lift_f32hi((uint64_t)(uVar17)) + fVar16,
                             (fVar12 + fVar12) / lift_f32lo((uint64_t)(uVar17)) + fVar14);
      }
      else {
        if ((param_2 != 0x80011c) || (param_3 != 3)) goto LAB_004db524;
        uVar18 = (decltype(uVar18))NEON_fmov(0xbf800000,4);
        uVar15 = 4;
        fVar12 = lift_f32lo(*(undefined8 *)((long)param_5 + 4));
        fVar13 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 4)));
        lVar10 = 2;
        uVar17 = (decltype(uVar17))NEON_ucvtf(**(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8),4);
        fVar14 = lift_f32lo((uint64_t)(uVar18));
        fVar16 = lift_f32hi((uint64_t)(uVar18));
        *puVar4 = CONCAT44((fVar13 + fVar13) / lift_f32hi((uint64_t)(uVar17)) + fVar16,
                           (fVar12 + fVar12) / lift_f32lo((uint64_t)(uVar17)) + fVar14);
        *(undefined4 *)(puVar4 + 1) = *(undefined4 *)param_5;
        puVar9 = (undefined8 *)(*(undefined8 **)puVar2);
        fVar12 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x14));
        fVar13 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x14)));
        uVar17 = (decltype(uVar17))NEON_ucvtf(*puVar9,4);
        *(ulong *)((long)puVar4 + 0x14) =
             CONCAT44((fVar13 + fVar13) / lift_f32hi((uint64_t)(uVar17)) + fVar16,
                      (fVar12 + fVar12) / lift_f32lo((uint64_t)(uVar17)) + fVar14);
        *(undefined4 *)((long)puVar4 + 0x1c) = *(undefined4 *)((long)param_5 + 0x10);
        fVar12 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x24));
        fVar13 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x24)));
        uVar17 = (decltype(uVar17))NEON_ucvtf(*puVar9,4);
        puVar4[5] = CONCAT44((fVar13 + fVar13) / lift_f32hi((uint64_t)(uVar17)) + fVar16,
                             (fVar12 + fVar12) / lift_f32lo((uint64_t)(uVar17)) + fVar14);
        uVar11 = *(undefined4 *)((long)param_5 + 0x20);
        uVar6 = (undefined1)((uint)uVar11 >> 8);
        uVar7 = (undefined1)((uint)uVar11 >> 0x10);
        uVar8 = (undefined1)((uint)uVar11 >> 0x18);
      }
      goto LAB_004db508;
    }
LAB_004db524:
    if (param_3 < 1) goto LAB_004db544;
    uVar15 = 5;
  }
  plVar5 = (long *)(*(long **)puVar3);
  lift_icall((void *)(*plVar5 + 0x48), plVar5,uVar15,param_3);
LAB_004db544:
  subGuDrawArray(param_1,param_2,param_3,param_4,param_5);
  return;
}


static lift_fn_register lift_reg_subGuMDrawArray(0x3db254UL, (void *)static_cast<void (*)(int, int, int, void *, void *)>(&subGuMDrawArray));
