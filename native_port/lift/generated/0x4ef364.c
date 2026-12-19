#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Ps1ToCocosPosWH @ 0x4ef364

/* xpLibgpu_Ps1ToCocosPosWH(float, float, float&, float&) */

void xpLibgpu_Ps1ToCocosPosWH(float param_1,float param_2,float *param_3,float *param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  
  if (*(int *)((*(unsigned char **)&PTR_s_instance_00bc0fd0) + 0x1c) == 6) {
    *param_3 = (param_1 * 1280.0) / 394.0;
    *param_4 = (param_2 * 1280.0) / 394.0;
    return;
  }
  fVar2 = (float)NEON_ucvtf(*(undefined4 *)(*(long *)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8) + 8));
  fVar1 = fVar2 / 480.0;
  fVar3 = *(float *)lift_load(&PTR_g_ScrScale_00bc5fd8, 0, 8);
  fVar2 = (1280.0 / fVar2) *
          fVar1 * ((fVar1 * (float)(int)*(short *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 0x1c)) /
                  (fVar1 * (float)(int)*(short *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 0x14)));
  *param_3 = (*(float *)((*(unsigned char **)&PTR_g_ScrScale_00bc5fd8) + 8) / fVar1) * param_1 * fVar2;
  *param_4 = (fVar3 / fVar1) * param_2 * fVar2;
  return;
}


static lift_fn_register lift_reg_xpLibgpu_Ps1ToCocosPosWH(0x3ef364UL, (void *)static_cast<void (*)(float, float, float *, float *)>(&xpLibgpu_Ps1ToCocosPosWH));
