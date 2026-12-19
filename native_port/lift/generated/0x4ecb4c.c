#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004ec930(int param_1);
// OffScreenToDrawBuffer @ 0x4ecb4c

/* xpLibgpu_OffScreenToDrawBuffer() */

extern "C" void xpLibgpu_OffScreenToDrawBuffer(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  
  puVar6 = (decltype(puVar6))lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8);
  puVar5 = (decltype(puVar5))lift_load(&PTR_g_frameBufferInfos_00bc48b8, 0, 8);
  uVar2 = *(undefined4 *)((*(unsigned char **)&PTR_g_frameBufferInfos_00bc48b8) + 0x20);
  *(undefined **)lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8) = (*(unsigned char **)&PTR_g_frameBufferInfos_00bc48b8) + 0x18;
  puVar4 = (decltype(puVar4))lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8);
  *(undefined4 *)lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8) = 1;
  glBindFramebuffer(0x8d40,uVar2);
  glGetError();
  puVar3 = (decltype(puVar3))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
  uVar2 = **(undefined4 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
  uVar1 = (*(undefined4 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8))[1];
  glViewport(0,0,uVar2,uVar1);
  glGetError();
  glEnable(0xc11);
  glGetError();
  glScissor(0,0,uVar2,uVar1);
  glGetError();
  glClearColor(0,0,0,0);
  glGetError();
  glClear(0x4000);
  glGetError();
  FUN_004ec930((int)(2));
  uVar2 = *(undefined4 *)(puVar5 + 8);
  *(undefined **)puVar6 = puVar5;
  *(undefined4 *)puVar4 = 1;
  glBindFramebuffer(0x8d40,uVar2);
  glGetError();
  uVar2 = **(undefined4 **)puVar3;
  uVar1 = (*(undefined4 **)puVar3)[1];
  glViewport(0,0,uVar2,uVar1);
  glGetError();
  glEnable(0xc11);
  glGetError();
  glScissor(0,0,uVar2,uVar1);
  glGetError();
  fVar7 = (float)NEON_ucvtf((uint)(byte)(*(unsigned char **)&PTR_g_Env_00bc0128)[0x31]);
  fVar8 = (float)NEON_ucvtf((uint)(byte)(*(unsigned char **)&PTR_g_Env_00bc0128)[0x32]);
  fVar9 = (float)NEON_ucvtf((uint)(byte)(*(unsigned char **)&PTR_g_Env_00bc0128)[0x33]);
  fVar10 = (float)NEON_ucvtf((uint)(byte)(*(unsigned char **)&PTR_g_xpDEnv_00bc38b8)[0x32]);
  glClearColor(fVar7 / 255.0,fVar8 / 255.0,fVar9 / 255.0,fVar10 / 255.0);
  glGetError();
  glClear(0x4000);
  glGetError();
  FUN_004ec930((int)(2));
  return;
}


static lift_fn_register lift_reg_xpLibgpu_OffScreenToDrawBuffer(0x3ecb4cUL, (void *)static_cast<void (*)()>(&xpLibgpu_OffScreenToDrawBuffer));
