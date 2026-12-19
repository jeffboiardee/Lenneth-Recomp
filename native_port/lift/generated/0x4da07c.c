#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004db09c(float param_1,float param_2,long param_3,uint param_4);
// subGuDrawArray @ 0x4da07c

/* subGuDrawArray(int, int, int, void const*, void const*) */

void subGuDrawArray(int param_1,int param_2,int param_3,void *param_4,void *param_5)

{
  uint uVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined8 *puVar6;
  undefined1 uVar7;
  long *plVar8;
  undefined4 *puVar9;
  code *pcVar10;
  undefined1 uVar11;
  undefined4 *puVar12;
  undefined1 uVar13;
  long lVar14;
  undefined8 *puVar15;
  undefined8 uVar16;
  uint uVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  undefined8 uVar21;
  float fVar22;
  undefined8 uVar23;
  undefined8 uVar24;
  
  uVar17 = (decltype(uVar17))lift_load(&DAT_00bf600c, 0, 8);
  puVar5 = (decltype(puVar5))lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8);
  plVar8 = (long *)(*(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8));
  uVar3 = (undefined1)(*(int32_t *)&DAT_00bf600c);
  uVar13 = (undefined1)((*(int32_t *)&DAT_00bf600c) >> 0x18);
  uVar7 = (undefined1)((*(int32_t *)&DAT_00bf600c) >> 8);
  uVar11 = (undefined1)((*(int32_t *)&DAT_00bf600c) >> 0x10);
  if ((param_2 & 3U) == 0) {
    lift_icall((void *)(*plVar8 + 0x30), plVar8,lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8));
    puVar6 = (undefined8 *)lift_icall((void *)(**(long **)puVar5 + 0x38), *(long **)puVar5);
    puVar4 = (decltype(puVar4))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
    switch(param_1) {
    case 1:
      if ((param_2 == 0x800100) && (param_3 == 2)) {
        uVar21 = (decltype(uVar21))NEON_fmov(0xbf800000,4);
        fVar18 = lift_f32lo(*(undefined8 *)param_5);
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)param_5));
        uVar23 = **(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
        *(undefined1 *)(puVar6 + 1) = uVar3;
        *(undefined1 *)((long)puVar6 + 9) = uVar7;
        *(undefined1 *)((long)puVar6 + 10) = uVar11;
        uVar23 = (decltype(uVar23))NEON_ucvtf(uVar23,4);
        fVar20 = lift_f32hi((uint64_t)(uVar21));
        *(undefined1 *)((long)puVar6 + 0xb) = uVar13;
        *puVar6 = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar23)) + fVar20,
                           (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar23)) + lift_f32lo((uint64_t)(uVar21)));
        param_3 = 2;
        uVar16 = 3;
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0xc));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0xc)));
        lVar14 = 1;
        uVar23 = (decltype(uVar23))NEON_ucvtf(**(undefined8 **)puVar4,4);
        *(ulong *)((long)puVar6 + 0x14) =
             CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar23)) + fVar20,
                      (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar23)) + lift_f32lo((uint64_t)(uVar21)));
      }
      else {
        if ((param_2 != 0x80011c) || (param_3 != 2)) goto LAB_004db074;
        uVar23 = (decltype(uVar23))NEON_fmov(0xbf800000,4);
        uVar1 = uVar17 >> 0x18;
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 4));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 4)));
        param_3 = 2;
        uVar16 = 3;
        uVar21 = (decltype(uVar21))NEON_ucvtf(**(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8),4);
        fVar20 = lift_f32hi((uint64_t)(uVar23));
        *puVar6 = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar20,
                           (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + lift_f32lo((uint64_t)(uVar23)));
        uVar17 = *(uint *)param_5;
        *(char *)(puVar6 + 1) = (char)uVar17;
        *(char *)((long)puVar6 + 9) = (char)(uVar17 >> 8);
        *(char *)((long)puVar6 + 10) = (char)(uVar17 >> 0x10);
        *(char *)((long)puVar6 + 0xb) = (char)((ulong)((uVar17 >> 0x18) * uVar1) / 0xff);
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x14));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x14)));
        uVar21 = (decltype(uVar21))NEON_ucvtf(**(undefined8 **)puVar4,4);
        *(ulong *)((long)puVar6 + 0x14) =
             CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar20,
                      (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + lift_f32lo((uint64_t)(uVar23)));
        uVar17 = *(uint *)((long)param_5 + 0x10);
        uVar7 = (undefined1)(uVar17 >> 8);
        uVar11 = (undefined1)(uVar17 >> 0x10);
        uVar13 = (undefined1)(((uVar17 >> 0x18) * uVar1) / 0xff);
        lVar14 = 1;
      }
      break;
    case 2:
      if ((param_2 == 0x800100) && (param_3 == 3)) {
        uVar23 = (decltype(uVar23))NEON_fmov(0xbf800000,4);
        fVar18 = lift_f32lo(*(undefined8 *)param_5);
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)param_5));
        uVar21 = **(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
        *(undefined1 *)(puVar6 + 1) = uVar3;
        *(undefined1 *)((long)puVar6 + 9) = uVar7;
        *(undefined1 *)((long)puVar6 + 10) = uVar11;
        uVar21 = (decltype(uVar21))NEON_ucvtf(uVar21,4);
        fVar20 = lift_f32hi((uint64_t)(uVar23));
        *(undefined1 *)((long)puVar6 + 0xb) = uVar13;
        *puVar6 = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar20,
                           (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + lift_f32lo((uint64_t)(uVar23)));
        puVar15 = (undefined8 *)(*(undefined8 **)puVar4);
        uVar16 = 3;
        uVar21 = *puVar15;
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0xc));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0xc)));
        *(undefined1 *)((long)puVar6 + 0x1c) = uVar3;
        *(undefined1 *)((long)puVar6 + 0x1d) = uVar7;
        uVar21 = (decltype(uVar21))NEON_ucvtf(uVar21,4);
        *(undefined1 *)((long)puVar6 + 0x1e) = uVar11;
        *(undefined1 *)((long)puVar6 + 0x1f) = uVar13;
        *(ulong *)((long)puVar6 + 0x14) =
             CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar20,
                      (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + lift_f32lo((uint64_t)(uVar23)));
        uVar21 = *(undefined8 *)((long)param_5 + 0x18);
        goto LAB_004da924;
      }
      if ((param_2 == 0x800100) && (param_3 == 4)) {
        uVar21 = (decltype(uVar21))NEON_fmov(0xbf800000,4);
        fVar18 = lift_f32lo(*(undefined8 *)param_5);
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)param_5));
        uVar23 = **(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
        *(undefined1 *)(puVar6 + 1) = uVar3;
        *(undefined1 *)((long)puVar6 + 9) = uVar7;
        *(undefined1 *)((long)puVar6 + 10) = uVar11;
        uVar23 = (decltype(uVar23))NEON_ucvtf(uVar23,4);
        fVar20 = lift_f32lo((uint64_t)(uVar21));
        fVar22 = lift_f32hi((uint64_t)(uVar21));
        *(undefined1 *)((long)puVar6 + 0xb) = uVar13;
        *puVar6 = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar23)) + fVar22,
                           (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar23)) + fVar20);
        puVar15 = (undefined8 *)(*(undefined8 **)puVar4);
        uVar21 = *puVar15;
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0xc));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0xc)));
        *(undefined1 *)((long)puVar6 + 0x1c) = uVar3;
        *(undefined1 *)((long)puVar6 + 0x1d) = uVar7;
        uVar21 = (decltype(uVar21))NEON_ucvtf(uVar21,4);
        *(undefined1 *)((long)puVar6 + 0x1e) = uVar11;
        *(undefined1 *)((long)puVar6 + 0x1f) = uVar13;
        *(ulong *)((long)puVar6 + 0x14) =
             CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                      (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
        uVar21 = *(undefined8 *)((long)param_5 + 0x18);
        uVar23 = *puVar15;
        *(undefined1 *)(puVar6 + 6) = uVar3;
        *(undefined1 *)((long)puVar6 + 0x31) = uVar7;
        fVar18 = lift_f32lo((uint64_t)(uVar21));
        fVar19 = lift_f32hi((uint64_t)(uVar21));
        uVar21 = (decltype(uVar21))NEON_ucvtf(uVar23,4);
        *(undefined1 *)((long)puVar6 + 0x32) = uVar11;
        *(undefined1 *)((long)puVar6 + 0x33) = uVar13;
        puVar6[5] = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                             (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x24));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x24)));
        uVar21 = (decltype(uVar21))NEON_ucvtf(*puVar15,4);
        *(ulong *)((long)puVar6 + 0x3c) =
             CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                      (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
      }
      else {
        if ((param_2 == 0x80011c) && (param_3 == 3)) {
          uVar23 = (decltype(uVar23))NEON_fmov(0xbf800000,4);
          uVar1 = uVar17 >> 0x18;
          fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 4));
          fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 4)));
          uVar16 = 3;
          param_3 = 3;
          uVar21 = (decltype(uVar21))NEON_ucvtf(**(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8),4);
          fVar20 = lift_f32lo((uint64_t)(uVar23));
          fVar22 = lift_f32hi((uint64_t)(uVar23));
          *puVar6 = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                             (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
          uVar17 = *(uint *)param_5;
          *(char *)(puVar6 + 1) = (char)uVar17;
          *(char *)((long)puVar6 + 9) = (char)(uVar17 >> 8);
          *(char *)((long)puVar6 + 10) = (char)(uVar17 >> 0x10);
          *(char *)((long)puVar6 + 0xb) = (char)((ulong)((uVar17 >> 0x18) * uVar1) / 0xff);
          puVar15 = (undefined8 *)(*(undefined8 **)puVar4);
          fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x14));
          fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x14)));
          uVar21 = (decltype(uVar21))NEON_ucvtf(*puVar15,4);
          *(ulong *)((long)puVar6 + 0x14) =
               CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                        (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
          uVar17 = *(uint *)((long)param_5 + 0x10);
          *(char *)((long)puVar6 + 0x1c) = (char)uVar17;
          *(char *)((long)puVar6 + 0x1d) = (char)(uVar17 >> 8);
          *(char *)((long)puVar6 + 0x1e) = (char)(uVar17 >> 0x10);
          *(char *)((long)puVar6 + 0x1f) = (char)((ulong)((uVar17 >> 0x18) * uVar1) / 0xff);
          lVar14 = 2;
          fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x24));
          fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x24)));
          uVar21 = (decltype(uVar21))NEON_ucvtf(*puVar15,4);
          puVar6[5] = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                               (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
          uVar17 = *(uint *)((long)param_5 + 0x20);
          uVar7 = (undefined1)(uVar17 >> 8);
          uVar11 = (undefined1)(uVar17 >> 0x10);
          uVar13 = (undefined1)(((uVar17 >> 0x18) * uVar1) / 0xff);
          break;
        }
        if ((param_2 != 0x80011c) || (param_3 != 4)) goto LAB_004db074;
        uVar23 = (decltype(uVar23))NEON_fmov(0xbf800000,4);
        uVar1 = uVar17 >> 0x18;
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 4));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 4)));
        uVar21 = (decltype(uVar21))NEON_ucvtf(**(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8),4);
        fVar20 = lift_f32lo((uint64_t)(uVar23));
        fVar22 = lift_f32hi((uint64_t)(uVar23));
        *puVar6 = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                           (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
        uVar17 = *(uint *)param_5;
        *(char *)(puVar6 + 1) = (char)uVar17;
        *(char *)((long)puVar6 + 9) = (char)(uVar17 >> 8);
        *(char *)((long)puVar6 + 10) = (char)(uVar17 >> 0x10);
        *(char *)((long)puVar6 + 0xb) = (char)((ulong)((uVar17 >> 0x18) * uVar1) / 0xff);
        puVar15 = (undefined8 *)(*(undefined8 **)puVar4);
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x14));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x14)));
        uVar21 = (decltype(uVar21))NEON_ucvtf(*puVar15,4);
        *(ulong *)((long)puVar6 + 0x14) =
             CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                      (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
        uVar17 = *(uint *)((long)param_5 + 0x10);
        *(char *)((long)puVar6 + 0x1c) = (char)uVar17;
        *(char *)((long)puVar6 + 0x1d) = (char)(uVar17 >> 8);
        *(char *)((long)puVar6 + 0x1e) = (char)(uVar17 >> 0x10);
        *(char *)((long)puVar6 + 0x1f) = (char)((ulong)((uVar17 >> 0x18) * uVar1) / 0xff);
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x24));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x24)));
        uVar21 = (decltype(uVar21))NEON_ucvtf(*puVar15,4);
        puVar6[5] = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                             (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
        uVar17 = *(uint *)((long)param_5 + 0x20);
        *(char *)(puVar6 + 6) = (char)uVar17;
        *(char *)((long)puVar6 + 0x31) = (char)(uVar17 >> 8);
        *(char *)((long)puVar6 + 0x32) = (char)(uVar17 >> 0x10);
        *(char *)((long)puVar6 + 0x33) = (char)((ulong)((uVar17 >> 0x18) * uVar1) / 0xff);
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x34));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x34)));
        uVar21 = (decltype(uVar21))NEON_ucvtf(*puVar15,4);
        *(ulong *)((long)puVar6 + 0x3c) =
             CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                      (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
        uVar17 = *(uint *)((long)param_5 + 0x30);
        uVar13 = (undefined1)(((uVar17 >> 0x18) * uVar1) / 0xff);
      }
      uVar11 = (undefined1)(uVar17 >> 0x10);
      uVar7 = (undefined1)(uVar17 >> 8);
      lVar14 = 3;
      param_3 = 4;
      uVar16 = 3;
      break;
    case 3:
      if ((param_2 != 0x800102) || (param_3 != 3)) goto LAB_004db074;
      uVar23 = (decltype(uVar23))NEON_fmov(0xbf800000,4);
      fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 8));
      fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 8)));
      uVar21 = **(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
      *(undefined1 *)(puVar6 + 1) = uVar3;
      *(undefined1 *)((long)puVar6 + 9) = uVar7;
      *(undefined1 *)((long)puVar6 + 10) = uVar11;
      uVar21 = (decltype(uVar21))NEON_ucvtf(uVar21,4);
      fVar20 = lift_f32hi((uint64_t)(uVar23));
      *(undefined1 *)((long)puVar6 + 0xb) = uVar13;
      *puVar6 = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar20,
                         (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + lift_f32lo((uint64_t)(uVar23)));
      puVar15 = (undefined8 *)(*(undefined8 **)puVar4);
      uVar16 = 4;
      uVar21 = *puVar15;
      fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x1c));
      fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x1c)));
      *(undefined1 *)((long)puVar6 + 0x1c) = uVar3;
      *(undefined1 *)((long)puVar6 + 0x1d) = uVar7;
      uVar21 = (decltype(uVar21))NEON_ucvtf(uVar21,4);
      *(undefined1 *)((long)puVar6 + 0x1e) = uVar11;
      *(undefined1 *)((long)puVar6 + 0x1f) = uVar13;
      *(ulong *)((long)puVar6 + 0x14) =
           CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar20,
                    (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + lift_f32lo((uint64_t)(uVar23)));
      uVar21 = *(undefined8 *)((long)param_5 + 0x30);
LAB_004da924:
      param_3 = 3;
      lVar14 = 2;
      fVar18 = lift_f32hi((uint64_t)(uVar21));
      uVar24 = (decltype(uVar24))NEON_ucvtf(*puVar15,4);
      puVar6[5] = CONCAT44((fVar18 + fVar18) / lift_f32hi((uint64_t)(uVar24)) +
                           lift_f32hi((uint64_t)(uVar23)),
                           (lift_f32lo((uint64_t)(uVar21)) + lift_f32lo((uint64_t)(uVar21))) / lift_f32lo((uint64_t)(uVar24)) + lift_f32lo((uint64_t)(uVar23)));
      break;
    case 4:
      if ((param_2 != 0x80011c) || (param_3 != 4)) {
        if ((param_2 != 0x800100) || (param_3 != 4)) goto LAB_004db074;
        uVar23 = (decltype(uVar23))NEON_fmov(0xbf800000,4);
        fVar18 = lift_f32lo(*(undefined8 *)param_5);
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)param_5));
        uVar21 = **(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
        *(undefined1 *)(puVar6 + 1) = uVar3;
        *(undefined1 *)((long)puVar6 + 9) = uVar7;
        *(undefined1 *)((long)puVar6 + 10) = uVar11;
        uVar21 = (decltype(uVar21))NEON_ucvtf(uVar21,4);
        fVar20 = lift_f32lo((uint64_t)(uVar23));
        fVar22 = lift_f32hi((uint64_t)(uVar23));
        *(undefined1 *)((long)puVar6 + 0xb) = uVar13;
        *puVar6 = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                           (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
        puVar15 = (undefined8 *)(*(undefined8 **)puVar4);
        uVar21 = *puVar15;
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0xc));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0xc)));
        *(undefined1 *)((long)puVar6 + 0x1c) = uVar3;
        *(undefined1 *)((long)puVar6 + 0x1d) = uVar7;
        uVar21 = (decltype(uVar21))NEON_ucvtf(uVar21,4);
        *(undefined1 *)((long)puVar6 + 0x1e) = uVar11;
        *(undefined1 *)((long)puVar6 + 0x1f) = uVar13;
        *(ulong *)((long)puVar6 + 0x14) =
             CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                      (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
        uVar21 = *(undefined8 *)((long)param_5 + 0x18);
        uVar16 = *puVar15;
        *(undefined1 *)(puVar6 + 6) = uVar3;
        *(undefined1 *)((long)puVar6 + 0x31) = uVar7;
        fVar18 = lift_f32lo((uint64_t)(uVar21));
        fVar19 = lift_f32hi((uint64_t)(uVar21));
        uVar21 = (decltype(uVar21))NEON_ucvtf(uVar16,4);
        *(undefined1 *)((long)puVar6 + 0x32) = uVar11;
        *(undefined1 *)((long)puVar6 + 0x33) = uVar13;
        puVar6[5] = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                             (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
        uVar21 = *(undefined8 *)((long)param_5 + 0x24);
        goto LAB_004dadcc;
      }
      uVar23 = (decltype(uVar23))NEON_fmov(0xbf800000,4);
      uVar1 = uVar17 >> 0x18;
      fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 4));
      fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 4)));
      param_3 = 4;
      uVar16 = 5;
      uVar21 = (decltype(uVar21))NEON_ucvtf(**(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8),4);
      fVar20 = lift_f32lo((uint64_t)(uVar23));
      fVar22 = lift_f32hi((uint64_t)(uVar23));
      *puVar6 = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                         (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
      uVar17 = *(uint *)param_5;
      *(char *)(puVar6 + 1) = (char)uVar17;
      *(char *)((long)puVar6 + 9) = (char)(uVar17 >> 8);
      *(char *)((long)puVar6 + 10) = (char)(uVar17 >> 0x10);
      *(char *)((long)puVar6 + 0xb) = (char)((ulong)((uVar17 >> 0x18) * uVar1) / 0xff);
      puVar15 = (undefined8 *)(*(undefined8 **)puVar4);
      fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x14));
      fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x14)));
      uVar21 = (decltype(uVar21))NEON_ucvtf(*puVar15,4);
      *(ulong *)((long)puVar6 + 0x14) =
           CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                    (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
      uVar17 = *(uint *)((long)param_5 + 0x10);
      *(char *)((long)puVar6 + 0x1c) = (char)uVar17;
      *(char *)((long)puVar6 + 0x1d) = (char)(uVar17 >> 8);
      *(char *)((long)puVar6 + 0x1e) = (char)(uVar17 >> 0x10);
      *(char *)((long)puVar6 + 0x1f) = (char)((ulong)((uVar17 >> 0x18) * uVar1) / 0xff);
      fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x24));
      fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x24)));
      uVar21 = (decltype(uVar21))NEON_ucvtf(*puVar15,4);
      puVar6[5] = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                           (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
      uVar17 = *(uint *)((long)param_5 + 0x20);
      *(char *)(puVar6 + 6) = (char)uVar17;
      *(char *)((long)puVar6 + 0x31) = (char)(uVar17 >> 8);
      *(char *)((long)puVar6 + 0x32) = (char)(uVar17 >> 0x10);
      *(char *)((long)puVar6 + 0x33) = (char)((ulong)((uVar17 >> 0x18) * uVar1) / 0xff);
      fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x34));
      fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x34)));
      uVar21 = (decltype(uVar21))NEON_ucvtf(*puVar15,4);
      *(ulong *)((long)puVar6 + 0x3c) =
           CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                    (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
      uVar17 = *(uint *)((long)param_5 + 0x30);
      uVar7 = (undefined1)(uVar17 >> 8);
      uVar11 = (undefined1)(uVar17 >> 0x10);
      uVar13 = (undefined1)(((uVar17 >> 0x18) * uVar1) / 0xff);
      lVar14 = 3;
      break;
    default:
      return;
    case 6:
      if ((param_2 != 0x800100) || (param_3 != 2)) goto LAB_004db074;
      uVar23 = (decltype(uVar23))NEON_fmov(0xbf800000,4);
      fVar18 = lift_f32lo(*(undefined8 *)param_5);
      fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)param_5));
      uVar21 = **(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
      *(undefined1 *)(puVar6 + 1) = uVar3;
      *(undefined1 *)((long)puVar6 + 9) = uVar7;
      *(undefined1 *)((long)puVar6 + 10) = uVar11;
      uVar21 = (decltype(uVar21))NEON_ucvtf(uVar21,4);
      fVar20 = lift_f32lo((uint64_t)(uVar23));
      fVar22 = lift_f32hi((uint64_t)(uVar23));
      *(undefined1 *)((long)puVar6 + 0xb) = uVar13;
      *puVar6 = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                         (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
      fVar18 = *(float *)((long)param_5 + 0xc);
      puVar15 = (undefined8 *)(*(undefined8 **)puVar4);
      fVar19 = *(float *)((long)param_5 + 4);
      uVar21 = *puVar15;
      *(undefined1 *)((long)puVar6 + 0x1c) = uVar3;
      *(undefined1 *)((long)puVar6 + 0x1d) = uVar7;
      uVar21 = (decltype(uVar21))NEON_ucvtf(uVar21,4);
      *(undefined1 *)((long)puVar6 + 0x1e) = uVar11;
      *(undefined1 *)((long)puVar6 + 0x1f) = uVar13;
      *(ulong *)((long)puVar6 + 0x14) =
           CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                    (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
      fVar18 = *(float *)param_5;
      uVar21 = *puVar15;
      fVar19 = *(float *)((long)param_5 + 0x10);
      *(undefined1 *)(puVar6 + 6) = uVar3;
      uVar21 = (decltype(uVar21))NEON_ucvtf(uVar21,4);
      *(undefined1 *)((long)puVar6 + 0x31) = uVar7;
      *(undefined1 *)((long)puVar6 + 0x32) = uVar11;
      *(undefined1 *)((long)puVar6 + 0x33) = uVar13;
      puVar6[5] = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                           (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
      uVar21 = *(undefined8 *)((long)param_5 + 0xc);
LAB_004dadcc:
      fVar18 = lift_f32hi((uint64_t)(uVar21));
      param_3 = 4;
      uVar16 = 5;
      uVar24 = (decltype(uVar24))NEON_ucvtf(*puVar15,4);
      *(ulong *)((long)puVar6 + 0x3c) =
           CONCAT44((fVar18 + fVar18) / lift_f32hi((uint64_t)(uVar24)) +
                    lift_f32hi((uint64_t)(uVar23)),
                    (lift_f32lo((uint64_t)(uVar21)) + lift_f32lo((uint64_t)(uVar21))) / lift_f32lo((uint64_t)(uVar24)) + lift_f32lo((uint64_t)(uVar23)));
      lVar14 = 3;
    }
    *(char *)((long)puVar6 + lVar14 * 0x14 + 8) = (char)uVar17;
    *(undefined1 *)((long)puVar6 + lVar14 * 0x14 + 9) = uVar7;
    *(undefined1 *)((long)puVar6 + lVar14 * 0x14 + 10) = uVar11;
    *(undefined1 *)((long)puVar6 + lVar14 * 0x14 + 0xb) = uVar13;
    plVar8 = (long *)(*(long **)puVar5);
    pcVar10 = (code *)(*(void **)(*plVar8 + 0x48));
  }
  else {
    puVar6 = (undefined8 *)lift_icall((void *)(*plVar8 + 0x38), plVar8);
    puVar4 = (decltype(puVar4))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
    if (param_1 == 3) {
      if ((param_2 == 0x800102) && (param_3 == 3)) {
        uVar21 = (decltype(uVar21))NEON_fmov(0xbf800000,4);
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 8));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 8)));
        uVar23 = **(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
        *(undefined1 *)(puVar6 + 1) = uVar3;
        *(undefined1 *)((long)puVar6 + 9) = uVar7;
        *(undefined1 *)((long)puVar6 + 10) = uVar11;
        uVar23 = (decltype(uVar23))NEON_ucvtf(uVar23,4);
        fVar20 = lift_f32lo((uint64_t)(uVar21));
        fVar22 = lift_f32hi((uint64_t)(uVar21));
        *(undefined1 *)((long)puVar6 + 0xb) = uVar13;
        *puVar6 = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar23)) + fVar22,
                           (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar23)) + fVar20);
        *(undefined8 *)((long)puVar6 + 0xc) = *(undefined8 *)param_5;
        puVar15 = (undefined8 *)(*(undefined8 **)puVar4);
        puVar12 = (undefined4 *)((long)param_5 + 0x2c);
        uVar21 = *puVar15;
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x1c));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x1c)));
        *(undefined1 *)((long)puVar6 + 0x1c) = uVar3;
        *(undefined1 *)((long)puVar6 + 0x1d) = uVar7;
        uVar21 = (decltype(uVar21))NEON_ucvtf(uVar21,4);
        *(undefined1 *)((long)puVar6 + 0x1e) = uVar11;
        *(undefined1 *)((long)puVar6 + 0x1f) = uVar13;
        *(ulong *)((long)puVar6 + 0x14) =
             CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                      (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
        puVar6[4] = (undefined8)(*(undefined8 *)((long)param_5 + 0x14));
        uVar21 = *(undefined8 *)((long)param_5 + 0x30);
        uVar23 = *puVar15;
        puVar9 = (undefined4 *)((long)param_5 + 0x28);
        *(undefined1 *)(puVar6 + 6) = uVar3;
        fVar18 = lift_f32lo((uint64_t)(uVar21));
        fVar19 = lift_f32hi((uint64_t)(uVar21));
        uVar21 = (decltype(uVar21))NEON_ucvtf(uVar23,4);
        *(undefined1 *)((long)puVar6 + 0x31) = uVar7;
        *(undefined1 *)((long)puVar6 + 0x32) = uVar11;
        *(undefined1 *)((long)puVar6 + 0x33) = uVar13;
        puVar6[5] = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                             (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
      }
      else {
        if ((param_2 != 0x80011e) || (param_3 != 3)) goto LAB_004db074;
        uVar23 = (decltype(uVar23))NEON_fmov(0xbf800000,4);
        uVar17 = uVar17 >> 0x18;
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0xc));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0xc)));
        uVar21 = (decltype(uVar21))NEON_ucvtf(**(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8),4);
        fVar20 = lift_f32lo((uint64_t)(uVar23));
        fVar22 = lift_f32hi((uint64_t)(uVar23));
        *puVar6 = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                           (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
        uVar1 = *(uint *)((long)param_5 + 8);
        *(char *)(puVar6 + 1) = (char)uVar1;
        *(char *)((long)puVar6 + 9) = (char)(uVar1 >> 8);
        *(char *)((long)puVar6 + 10) = (char)(uVar1 >> 0x10);
        *(char *)((long)puVar6 + 0xb) = (char)((ulong)((uVar1 >> 0x18) * uVar17) / 0xff);
        *(undefined8 *)((long)puVar6 + 0xc) = *(undefined8 *)param_5;
        puVar15 = (undefined8 *)(*(undefined8 **)puVar4);
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x28));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x28)));
        uVar21 = (decltype(uVar21))NEON_ucvtf(*puVar15,4);
        *(ulong *)((long)puVar6 + 0x14) =
             CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                      (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
        uVar1 = *(uint *)((long)param_5 + 0x24);
        *(char *)((long)puVar6 + 0x1c) = (char)uVar1;
        *(char *)((long)puVar6 + 0x1d) = (char)(uVar1 >> 8);
        *(char *)((long)puVar6 + 0x1e) = (char)(uVar1 >> 0x10);
        *(char *)((long)puVar6 + 0x1f) = (char)((ulong)((uVar1 >> 0x18) * uVar17) / 0xff);
        puVar6[4] = (undefined8)(*(undefined8 *)((long)param_5 + 0x1c));
        puVar9 = (undefined4 *)((long)param_5 + 0x38);
        puVar12 = (undefined4 *)((long)param_5 + 0x3c);
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x44));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x44)));
        uVar21 = (decltype(uVar21))NEON_ucvtf(*puVar15,4);
        puVar6[5] = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                             (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
        uVar1 = *(uint *)((long)param_5 + 0x40);
        *(char *)(puVar6 + 6) = (char)uVar1;
        *(char *)((long)puVar6 + 0x31) = (char)(uVar1 >> 8);
        *(char *)((long)puVar6 + 0x32) = (char)(uVar1 >> 0x10);
        *(char *)((long)puVar6 + 0x33) = (char)((ulong)((uVar1 >> 0x18) * uVar17) / 0xff);
      }
      uVar16 = 4;
      lVar14 = 2;
    }
    else {
      if (param_1 == 6) {
        if ((param_2 != 0x800102) || (param_3 != 2)) goto LAB_004db074;
        uVar21 = (decltype(uVar21))NEON_fmov(0xbf800000,4);
        fVar20 = lift_f32lo(*(undefined8 *)((long)param_5 + 8));
        fVar22 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 8)));
        uVar23 = **(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
        *(undefined1 *)(puVar6 + 1) = uVar3;
        *(undefined1 *)((long)puVar6 + 9) = uVar7;
        *(undefined1 *)((long)puVar6 + 10) = uVar11;
        uVar23 = (decltype(uVar23))NEON_ucvtf(uVar23,4);
        fVar18 = lift_f32lo((uint64_t)(uVar21));
        fVar19 = lift_f32hi((uint64_t)(uVar21));
        *(undefined1 *)((long)puVar6 + 0xb) = uVar13;
        *puVar6 = CONCAT44((fVar22 + fVar22) / lift_f32hi((uint64_t)(uVar23)) + fVar19,
                           (fVar20 + fVar20) / lift_f32lo((uint64_t)(uVar23)) + fVar18);
        param_3 = 4;
        *(undefined8 *)((long)puVar6 + 0xc) = *(undefined8 *)param_5;
        fVar20 = *(float *)((long)param_5 + 0x1c);
        puVar15 = (undefined8 *)(*(undefined8 **)puVar4);
        fVar22 = *(float *)((long)param_5 + 0xc);
        uVar21 = *puVar15;
        *(undefined1 *)((long)puVar6 + 0x1c) = uVar3;
        *(undefined1 *)((long)puVar6 + 0x1d) = uVar7;
        uVar21 = (decltype(uVar21))NEON_ucvtf(uVar21,4);
        *(undefined1 *)((long)puVar6 + 0x1e) = uVar11;
        *(undefined1 *)((long)puVar6 + 0x1f) = uVar13;
        *(ulong *)((long)puVar6 + 0x14) =
             CONCAT44((fVar22 + fVar22) / lift_f32hi((uint64_t)(uVar21)) + fVar19,
                      (fVar20 + fVar20) / lift_f32lo((uint64_t)(uVar21)) + fVar18);
        puVar9 = (undefined4 *)((long)param_5 + 0x14);
        uVar2 = *(undefined4 *)((long)param_5 + 4);
        *(undefined4 *)(puVar6 + 4) = *puVar9;
        *(undefined4 *)((long)puVar6 + 0x24) = uVar2;
        fVar20 = *(float *)((long)param_5 + 8);
        uVar21 = *puVar15;
        fVar22 = *(float *)((long)param_5 + 0x20);
        *(undefined1 *)(puVar6 + 6) = uVar3;
        uVar21 = (decltype(uVar21))NEON_ucvtf(uVar21,4);
        *(undefined1 *)((long)puVar6 + 0x31) = uVar7;
        *(undefined1 *)((long)puVar6 + 0x32) = uVar11;
        *(undefined1 *)((long)puVar6 + 0x33) = uVar13;
        puVar6[5] = CONCAT44((fVar22 + fVar22) / lift_f32hi((uint64_t)(uVar21)) + fVar19,
                             (fVar20 + fVar20) / lift_f32lo((uint64_t)(uVar21)) + fVar18);
        puVar12 = (undefined4 *)((long)param_5 + 0x18);
        uVar2 = *puVar12;
        *(undefined4 *)((long)puVar6 + 0x34) = *(undefined4 *)param_5;
        *(undefined4 *)(puVar6 + 7) = uVar2;
        uVar21 = *(undefined8 *)((long)param_5 + 0x1c);
        uVar23 = *puVar15;
        *(undefined1 *)((long)puVar6 + 0x44) = uVar3;
        *(undefined1 *)((long)puVar6 + 0x45) = uVar7;
        fVar20 = lift_f32lo((uint64_t)(uVar21));
        fVar22 = lift_f32hi((uint64_t)(uVar21));
        uVar21 = (decltype(uVar21))NEON_ucvtf(uVar23,4);
        *(undefined1 *)((long)puVar6 + 0x46) = uVar11;
        *(undefined1 *)((long)puVar6 + 0x47) = uVar13;
        uVar21 = (decltype(uVar21))CONCAT44((fVar22 + fVar22) / lift_f32hi((uint64_t)(uVar21)) + fVar19,
                          (fVar20 + fVar20) / lift_f32lo((uint64_t)(uVar21)) + fVar18);
      }
      else {
        if (param_1 != 4) goto LAB_004db074;
        if ((param_2 != 0x800102) || (param_3 != 4)) {
          if ((param_2 != 0x80011e) || (param_3 != 4)) goto LAB_004db074;
          uVar21 = (decltype(uVar21))NEON_fmov(0xbf800000,4);
          uVar17 = uVar17 >> 0x18;
          fVar20 = lift_f32lo(*(undefined8 *)((long)param_5 + 0xc));
          fVar22 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0xc)));
          uVar16 = 5;
          uVar23 = (decltype(uVar23))NEON_ucvtf(**(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8),4);
          fVar18 = lift_f32lo((uint64_t)(uVar21));
          fVar19 = lift_f32hi((uint64_t)(uVar21));
          *puVar6 = CONCAT44((fVar22 + fVar22) / lift_f32hi((uint64_t)(uVar23)) + fVar19,
                             (fVar20 + fVar20) / lift_f32lo((uint64_t)(uVar23)) + fVar18);
          uVar1 = *(uint *)((long)param_5 + 8);
          *(char *)(puVar6 + 1) = (char)uVar1;
          *(char *)((long)puVar6 + 9) = (char)(uVar1 >> 8);
          *(char *)((long)puVar6 + 10) = (char)(uVar1 >> 0x10);
          *(char *)((long)puVar6 + 0xb) = (char)((ulong)((uVar1 >> 0x18) * uVar17) / 0xff);
          *(undefined8 *)((long)puVar6 + 0xc) = *(undefined8 *)param_5;
          puVar15 = (undefined8 *)(*(undefined8 **)puVar4);
          fVar20 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x28));
          fVar22 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x28)));
          uVar21 = (decltype(uVar21))NEON_ucvtf(*puVar15,4);
          *(ulong *)((long)puVar6 + 0x14) =
               CONCAT44((fVar22 + fVar22) / lift_f32hi((uint64_t)(uVar21)) + fVar19,
                        (fVar20 + fVar20) / lift_f32lo((uint64_t)(uVar21)) + fVar18);
          uVar1 = *(uint *)((long)param_5 + 0x24);
          *(char *)((long)puVar6 + 0x1c) = (char)uVar1;
          *(char *)((long)puVar6 + 0x1d) = (char)(uVar1 >> 8);
          *(char *)((long)puVar6 + 0x1e) = (char)(uVar1 >> 0x10);
          *(char *)((long)puVar6 + 0x1f) = (char)((ulong)((uVar1 >> 0x18) * uVar17) / 0xff);
          puVar6[4] = (undefined8)(*(undefined8 *)((long)param_5 + 0x1c));
          fVar20 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x44));
          fVar22 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x44)));
          uVar21 = (decltype(uVar21))NEON_ucvtf(*puVar15,4);
          puVar6[5] = CONCAT44((fVar22 + fVar22) / lift_f32hi((uint64_t)(uVar21)) + fVar19,
                               (fVar20 + fVar20) / lift_f32lo((uint64_t)(uVar21)) + fVar18);
          uVar1 = *(uint *)((long)param_5 + 0x40);
          *(char *)(puVar6 + 6) = (char)uVar1;
          *(char *)((long)puVar6 + 0x31) = (char)(uVar1 >> 8);
          *(char *)((long)puVar6 + 0x32) = (char)(uVar1 >> 0x10);
          *(char *)((long)puVar6 + 0x33) = (char)((ulong)((uVar1 >> 0x18) * uVar17) / 0xff);
          *(undefined8 *)((long)puVar6 + 0x34) = *(undefined8 *)((long)param_5 + 0x38);
          puVar9 = (undefined4 *)((long)param_5 + 0x54);
          puVar12 = (undefined4 *)((long)param_5 + 0x58);
          fVar20 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x60));
          fVar22 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x60)));
          uVar21 = (decltype(uVar21))NEON_ucvtf(*puVar15,4);
          *(ulong *)((long)puVar6 + 0x3c) =
               CONCAT44((fVar22 + fVar22) / lift_f32hi((uint64_t)(uVar21)) + fVar19,
                        (fVar20 + fVar20) / lift_f32lo((uint64_t)(uVar21)) + fVar18);
          uVar1 = *(uint *)((long)param_5 + 0x5c);
          *(char *)((long)puVar6 + 0x44) = (char)uVar1;
          *(char *)((long)puVar6 + 0x45) = (char)(uVar1 >> 8);
          *(char *)((long)puVar6 + 0x46) = (char)(uVar1 >> 0x10);
          *(char *)((long)puVar6 + 0x47) = (char)((ulong)((uVar1 >> 0x18) * uVar17) / 0xff);
          lVar14 = 3;
          goto LAB_004da790;
        }
        uVar21 = (decltype(uVar21))NEON_fmov(0xbf800000,4);
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 8));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 8)));
        uVar23 = **(undefined8 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
        *(undefined1 *)(puVar6 + 1) = uVar3;
        *(undefined1 *)((long)puVar6 + 9) = uVar7;
        *(undefined1 *)((long)puVar6 + 10) = uVar11;
        uVar23 = (decltype(uVar23))NEON_ucvtf(uVar23,4);
        fVar20 = lift_f32lo((uint64_t)(uVar21));
        fVar22 = lift_f32hi((uint64_t)(uVar21));
        *(undefined1 *)((long)puVar6 + 0xb) = uVar13;
        *puVar6 = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar23)) + fVar22,
                           (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar23)) + fVar20);
        *(undefined8 *)((long)puVar6 + 0xc) = *(undefined8 *)param_5;
        puVar15 = (undefined8 *)(*(undefined8 **)puVar4);
        puVar12 = (undefined4 *)((long)param_5 + 0x40);
        uVar21 = *puVar15;
        fVar18 = lift_f32lo(*(undefined8 *)((long)param_5 + 0x1c));
        fVar19 = lift_f32hi((uint64_t)(*(undefined8 *)((long)param_5 + 0x1c)));
        *(undefined1 *)((long)puVar6 + 0x1c) = uVar3;
        *(undefined1 *)((long)puVar6 + 0x1d) = uVar7;
        uVar21 = (decltype(uVar21))NEON_ucvtf(uVar21,4);
        *(undefined1 *)((long)puVar6 + 0x1e) = uVar11;
        *(undefined1 *)((long)puVar6 + 0x1f) = uVar13;
        *(ulong *)((long)puVar6 + 0x14) =
             CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                      (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
        puVar6[4] = (undefined8)(*(undefined8 *)((long)param_5 + 0x14));
        uVar21 = *(undefined8 *)((long)param_5 + 0x30);
        uVar23 = *puVar15;
        *(undefined1 *)(puVar6 + 6) = uVar3;
        *(undefined1 *)((long)puVar6 + 0x31) = uVar7;
        fVar18 = lift_f32lo((uint64_t)(uVar21));
        fVar19 = lift_f32hi((uint64_t)(uVar21));
        uVar21 = (decltype(uVar21))NEON_ucvtf(uVar23,4);
        *(undefined1 *)((long)puVar6 + 0x32) = uVar11;
        *(undefined1 *)((long)puVar6 + 0x33) = uVar13;
        puVar6[5] = CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                             (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
        *(undefined8 *)((long)puVar6 + 0x34) = *(undefined8 *)((long)param_5 + 0x28);
        uVar21 = *(undefined8 *)((long)param_5 + 0x44);
        uVar23 = *puVar15;
        puVar9 = (undefined4 *)((long)param_5 + 0x3c);
        *(undefined1 *)((long)puVar6 + 0x44) = uVar3;
        fVar18 = lift_f32lo((uint64_t)(uVar21));
        fVar19 = lift_f32hi((uint64_t)(uVar21));
        uVar21 = (decltype(uVar21))NEON_ucvtf(uVar23,4);
        uVar21 = (decltype(uVar21))CONCAT44((fVar19 + fVar19) / lift_f32hi((uint64_t)(uVar21)) + fVar22,
                          (fVar18 + fVar18) / lift_f32lo((uint64_t)(uVar21)) + fVar20);
        *(undefined1 *)((long)puVar6 + 0x45) = uVar7;
        *(undefined1 *)((long)puVar6 + 0x46) = uVar11;
        *(undefined1 *)((long)puVar6 + 0x47) = uVar13;
      }
      uVar16 = 5;
      *(undefined8 *)((long)puVar6 + 0x3c) = uVar21;
      lVar14 = 3;
    }
LAB_004da790:
    uVar2 = *puVar12;
    *(undefined4 *)((long)puVar6 + lVar14 * 0x14 + 0xc) = *puVar9;
    *(undefined4 *)((long)puVar6 + lVar14 * 0x14 + 0x10) = uVar2;
    FUN_004db09c((float)(0x43800000), (float)(0x43800000), (long)(puVar6), (uint)(param_3));
    plVar8 = (long *)(*(long **)puVar5);
    pcVar10 = (code *)(*(void **)(*plVar8 + 0x40));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar10), plVar8,uVar16,param_3);
LAB_004db074:
  glColorMask(1,1,1,1);
  glGetError();
  return;
}


static lift_fn_register lift_reg_subGuDrawArray(0x3da07cUL, (void *)static_cast<void (*)(int, int, int, void *, void *)>(&subGuDrawArray));
