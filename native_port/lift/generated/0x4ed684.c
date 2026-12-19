#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ClearOffscreenDrawBuffer @ 0x4ed684

/* xpLibgpu_ClearOffscreenDrawBuffer(int) */

void xpLibgpu_ClearOffscreenDrawBuffer(int param_1)

{
  undefined *puVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  
  puVar10 = (decltype(puVar10))lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8);
  puVar9 = (decltype(puVar9))lift_load(&PTR_g_frameBufferInfos_00bc48b8, 0, 8);
  puVar7 = (decltype(puVar7))lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8);
  uVar3 = *(uint *)lift_load(&PTR_g_xpLibgpuBuffers_mode_00bc3190, 0, 8);
  uVar4 = *(undefined4 *)((*(unsigned char **)&PTR_g_frameBufferInfos_00bc48b8) + 0x28);
  puVar1 = (*(unsigned char **)&PTR_g_frameBufferInfos_00bc48b8) + 0x18;
  *(undefined **)lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8) = puVar1;
  *(undefined4 *)puVar7 = 2;
  glBindFramebuffer(0x8d40,uVar4);
  glGetError();
  puVar6 = (decltype(puVar6))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
  uVar4 = **(undefined4 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
  uVar2 = (*(undefined4 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8))[1];
  glViewport(0,0,uVar4,uVar2);
  glGetError();
  glEnable(0xc11);
  glGetError();
  glScissor(0,0,uVar4,uVar2);
  glGetError();
  glClearColor(0,0,0,0);
  glGetError();
  glClear(0x4000);
  glGetError();
  uVar4 = *(undefined4 *)(puVar9 + 0x10);
  *(undefined **)puVar10 = puVar9;
  *(undefined4 *)puVar7 = 2;
  glBindFramebuffer(0x8d40,uVar4);
  glGetError();
  uVar4 = **(undefined4 **)puVar6;
  uVar2 = (*(undefined4 **)puVar6)[1];
  glViewport(0,0,uVar4,uVar2);
  glGetError();
  glEnable(0xc11);
  glGetError();
  glScissor(0,0,uVar4,uVar2);
  glGetError();
  puVar8 = (decltype(puVar8))lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8);
  puVar5 = (decltype(puVar5))lift_load(&PTR_g_Env_00bc0128, 0, 8);
  fVar11 = (float)NEON_ucvtf((uint)(byte)(*(unsigned char **)&PTR_g_Env_00bc0128)[0x31]);
  fVar12 = (float)NEON_ucvtf((uint)(byte)(*(unsigned char **)&PTR_g_Env_00bc0128)[0x32]);
  fVar13 = (float)NEON_ucvtf((uint)(byte)(*(unsigned char **)&PTR_g_Env_00bc0128)[0x33]);
  fVar14 = (float)NEON_ucvtf((uint)(byte)(*(unsigned char **)&PTR_g_xpDEnv_00bc38b8)[0x32]);
  glClearColor(fVar11 / 255.0,fVar12 / 255.0,fVar13 / 255.0,fVar14 / 255.0);
  glGetError();
  glClear(0x4000);
  glGetError();
  if (param_1 != 0) {
    uVar4 = *(undefined4 *)(puVar9 + 0x20);
    *(undefined **)puVar10 = puVar1;
    *(undefined4 *)puVar7 = 1;
    glBindFramebuffer(0x8d40,uVar4);
    glGetError();
    uVar4 = **(undefined4 **)puVar6;
    uVar2 = (*(undefined4 **)puVar6)[1];
    glViewport(0,0,uVar4,uVar2);
    glGetError();
    glEnable(0xc11);
    glGetError();
    glScissor(0,0,uVar4,uVar2);
    glGetError();
    glClearColor(0,0,0,0);
    glGetError();
    glClear(0x4000);
    glGetError();
    uVar4 = *(undefined4 *)(puVar9 + 8);
    *(undefined **)puVar10 = puVar9;
    *(undefined4 *)puVar7 = 1;
    glBindFramebuffer(0x8d40,uVar4);
    glGetError();
    uVar4 = **(undefined4 **)puVar6;
    uVar2 = (*(undefined4 **)puVar6)[1];
    glViewport(0,0,uVar4,uVar2);
    glGetError();
    glEnable(0xc11);
    glGetError();
    glScissor(0,0,uVar4,uVar2);
    glGetError();
    fVar11 = (float)NEON_ucvtf((uint)(byte)puVar5[0x31]);
    fVar12 = (float)NEON_ucvtf((uint)(byte)puVar5[0x32]);
    fVar13 = (float)NEON_ucvtf((uint)(byte)puVar5[0x33]);
    fVar14 = (float)NEON_ucvtf((uint)(byte)puVar8[0x32]);
    glClearColor(fVar11 / 255.0,fVar12 / 255.0,fVar13 / 255.0,fVar14 / 255.0);
    glGetError();
    glClear(0x4000);
    glGetError();
  }
  xpLibgpu_BuffersSet(uVar3);
  return;
}


static lift_fn_register lift_reg_xpLibgpu_ClearOffscreenDrawBuffer(0x3ed684UL, (void *)static_cast<void (*)(int)>(&xpLibgpu_ClearOffscreenDrawBuffer));
