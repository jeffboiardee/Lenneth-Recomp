#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_004ec930 @ 0x4ec930

void FUN_004ec930(int param_1) LIFT_C_LABEL("FUN_004ec930");
void FUN_004ec930(int param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  uint uVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  short sVar12;
  short sVar13;
  short sVar14;
  
  glDisable(0xbe2);
  puVar2 = (decltype(puVar2))lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8);
  lift_icall((void *)(**(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) + 0x98), *(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8),1);
  puVar1 = (decltype(puVar1))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
  sVar6 = *(short *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 0x12);
  sVar12 = *(short *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 0x18);
  sVar14 = *(short *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 0x1a);
  sVar4 = *(short *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 0x1c);
  sVar5 = *(short *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 0x1e);
  sVar13 = *(short *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 0x10);
  sVar7 = *(short *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 0x14);
  sVar8 = *(short *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 0x16);
  fVar10 = (float)NEON_ucvtf(*(undefined4 *)(*(long *)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8) + 8));
  fVar10 = fVar10 / 480.0;
  lift_icall((void *)(**(long **)puVar2 + 0x90), *(long **)puVar2,
             fVar10 * (float)(long)sVar5 != fVar10 * (float)(long)sVar8 ||
             fVar10 * (float)(long)sVar7 != fVar10 * (float)(long)sVar4);
  xpLibgpu_setGuColor(0xffffffff);
  if (param_1 == 3) {
    uVar3 = *(uint *)lift_load(&PTR_g_offscreen_cap_tex_00bc2ba0, 0, 8);
    *(undefined4 *)lift_load(&PTR_g_offscreen_capture_draw_lifetime_00bc1488, 0, 8) = 4;
  }
  else if (param_1 == 2) {
    uVar3 = *(uint *)(*(long *)lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8) + 0x14);
  }
  else {
    if (param_1 != 1) {
      return;
    }
    uVar3 = *(uint *)(*(long *)lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8) + 0xc);
  }
  fVar9 = (float)NEON_ucvtf(**(undefined4 **)puVar1);
  fVar11 = (float)NEON_ucvtf((*(undefined4 **)puVar1)[1]);
  xpLibgpu_copyFrameBufferTextureToTexture(uVar3,fVar10 * (float)(int)sVar13,fVar10 * (float)(int)sVar6,fVar10 * (float)(int)sVar7
             ,fVar10 * (float)(int)sVar8,fVar9,fVar11,fVar10 * (float)(int)sVar12,
             fVar10 * (float)(int)sVar14,fVar10 * (float)(int)sVar4,fVar10 * (float)(int)sVar5,fVar9
             ,fVar11);
  lift_icall((void *)(**(long **)puVar2 + 0x90), *(long **)puVar2,0);
                    /* WARNING: Could not recover jumptable at 0x004ecb24. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(**(long **)puVar2 + 0x98), *(long **)puVar2,0);
  return;
}


static lift_fn_register lift_reg_FUN_004ec930(0x3ec930UL, (void *)static_cast<void (*)(int)>(&FUN_004ec930));
