#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Ps1ToCocosPosXY @ 0x4ef11c

/* xpLibgpu_Ps1ToCocosPosXY(float, float, float&, float&) */

void xpLibgpu_Ps1ToCocosPosXY(float param_1,float param_2,float *param_3,float *param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  short sVar5;
  
  if (*(int *)((*(unsigned char **)&PTR_s_instance_00bc0fd0) + 0x1c) == 6) {
    *param_3 = ((param_1 + 0.0) * 1280.0) / 394.0;
    fVar1 = (param_2 * 1280.0) / 394.0;
  }
  else {
    fVar4 = *(float *)lift_load(&PTR_g_ScrScale_00bc5fd8, 0, 8);
    fVar1 = (float)NEON_ucvtf(*(undefined4 *)(*(long *)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8) + 8));
    fVar2 = fVar1 / 480.0;
    sVar5 = *(short *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 0x1a);
    fVar3 = fVar2 * ((fVar2 * (float)(int)*(short *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 0x1c)) /
                    (fVar2 * (float)(int)*(short *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 0x14)));
    *param_3 = (1280.0 / fVar1) *
               (fVar2 * (float)(int)*(short *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 0x18) +
               (*(float *)((*(unsigned char **)&PTR_g_ScrScale_00bc5fd8) + 8) / fVar2) * param_1 * fVar3);
    fVar1 = (1280.0 / fVar1) * (fVar2 * (float)(int)sVar5 + (fVar4 / fVar2) * param_2 * fVar3);
  }
  *param_4 = 719.0 - fVar1;
  return;
}


static lift_fn_register lift_reg_xpLibgpu_Ps1ToCocosPosXY(0x3ef11cUL, (void *)static_cast<void (*)(float, float, float *, float *)>(&xpLibgpu_Ps1ToCocosPosXY));
