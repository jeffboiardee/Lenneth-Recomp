// NOTE: hand-fixed: 1 virtual call(s) had dropped the receiver; it is passed again.
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004dbcdc(ulong *param_1,undefined8 param_2,undefined8 param_3,void *param_4);
// DrawOTag @ 0x4db628

/* xpLibgpu_DrawOTag(unsigned long*) */

void xpLibgpu_DrawOTag(ulong *param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  code *pcVar7;
  int iVar8;
  long lVar9;
  ulong uVar10;
  uint uVar11;
  undefined4 uVar12;
  float fVar13;
  lift_vreg auVar14;
  
  puVar5 = (decltype(puVar5))lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8);
  puVar4 = (decltype(puVar4))lift_load(&PTR_g_frameBufferInfos_00bc48b8, 0, 8);
  puVar2 = (decltype(puVar2))lift_load(&PTR_g_DispMan_00bc2b20, 0, 8);
  if (LIFT_DATA_PTR_BYTE(0xac5838) != '\0') {
    *(undefined **)lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8) = (decltype(PTR_g_frameBufferCur_00bc5ef8))lift_load(&PTR_g_frameBufferInfos_00bc48b8, 0, 8);
    iVar8 = *(int *)puVar2;
    *(undefined4 *)lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8) = 0xffffffff;
    if (iVar8 != 2) {
      uVar10 = *param_1;
      if (iVar8 == 0) {
        *(undefined4 *)puVar2 = 1;
        *(undefined4 *)(puVar2 + 8) = 1;
      }
      if (*(int *)(puVar2 + 4) == 0) {
        iVar8 = xpLibgpu_CheckFlg(0x20);
        uVar11 = 1;
        if (iVar8 == 0) {
          uVar11 = 2;
        }
        xpLibgpu_BuffersSet(uVar11);
        *(undefined4 *)(puVar2 + 4) = 1;
      }
      glEnable(0xbe2);
      glGetError();
      glBlendEquation(0x8006);
      glGetError();
      glBlendFunc(0x302,0x303);
      glGetError();
      puVar3 = (decltype(puVar3))lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8);
      lift_icall((void *)(**(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) + 0x10), *(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8));
      glColorMask(1,1,1,1);
      glGetError();
      lift_icall((void *)(**(long **)puVar3 + 0x90), *(long **)puVar3,0);
      lift_icall((void *)(**(long **)puVar3 + 0x98), *(long **)puVar3,0);
      puVar6 = (decltype(puVar6))lift_load(&PTR_g_ScrScale_00bc5fd8, 0, 8);
      if (*(int *)lift_load(&PTR_g_VramMan_00bbfef0, 0, 8) - 3U < 5) {
                    /* WARNING: Could not recover jumptable at 0x004db770. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        lift_fcall((unsigned long)(((ulong)(&switchD_004db770::switchdataD_009e90e0)
                          [*(int *)lift_load(&PTR_g_VramMan_00bbfef0, 0, 8) - 3U] * 4 + 0x4db774)));
        return;
      }
      auVar14 = NEON_fmov_v(0x3f800000,4);
      lVar9 = *(long *)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
      *(long *)((*(unsigned char **)&PTR_g_ScrScale_00bc5fd8) + 8) = LIFT_LANE(auVar14, 8, 8);
      *(long *)puVar6 = LIFT_LANE(auVar14, 0, 8);
      uVar12 = *(undefined4 *)(lVar9 + 8);
      *(undefined4 *)(puVar6 + 0xc) = 0x3f800000;
      fVar13 = (float)NEON_ucvtf(uVar12);
      *(float *)(puVar6 + 8) = (fVar13 / 480.0) / 1.0;
      puVar1 = (decltype(puVar1))lift_load(&PTR_g_offscreen_capture_draw_lifetime_00bc1488, 0, 8);
      uVar12 = *(undefined4 *)(lVar9 + 8);
      *(undefined4 *)(puVar6 + 4) = 0x3f800000;
      fVar13 = (float)NEON_ucvtf(uVar12);
      iVar8 = *(int *)puVar1;
      *(float *)puVar6 = (fVar13 / 480.0) / 1.0;
      LIFT_DATA_PTR_BYTE(0xac4a58) = 0;
      if (0 < iVar8) {
        *(int *)puVar1 = iVar8 + -1;
      }
      FUN_004dbcdc(uVar10 & 0xfffffffffffffffc);
      if (*(int *)(puVar2 + 4) == 1) {
        xpLibgpu_BuffersSet(0);
        *(undefined4 *)(puVar2 + 4) = 0;
      }
      if (*(int *)puVar2 == 1) {
        *(undefined4 *)puVar2 = 2;
        *(undefined4 *)(puVar2 + 0xc) = 1;
      }
      pcVar7 = (decltype(pcVar7))lift_load(&DAT_00c25ed8, 0, 8);
      *(undefined4 *)(puVar2 + 8) = 0;
      *(undefined4 *)puVar2 = 0;
      if (pcVar7 != (void *)0x0) {
        lift_fcall((unsigned long)((unsigned long)pcVar7));
      }
      *(undefined4 *)(puVar2 + 0x18) = 0;
      glEnable(0xbe2);
      glGetError();
      glBlendEquation(0x8006);
      glGetError();
      glBlendFunc(0x302,0x303);
      glGetError();
      glColorMask(1,1,1,1);
      glGetError();
      lift_icall((void *)(**(long **)puVar3 + 0x18), *(long **)puVar3);
      xpLibgpu_BuffersSet(0);
      glGetError();
    }
    *(undefined **)puVar5 = puVar4;
  }
  return;
}


static lift_fn_register lift_reg_xpLibgpu_DrawOTag(0x3db628UL, (void *)static_cast<void (*)(ulong *)>(&xpLibgpu_DrawOTag));
