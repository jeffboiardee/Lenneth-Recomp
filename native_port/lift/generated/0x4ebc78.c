#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// forceClearFrameBuffers @ 0x4ebc78

/* xpLibgpu_forceClearFrameBuffers() */

void xpLibgpu_forceClearFrameBuffers(void)

{
  uint uVar1;
  undefined *puVar2;
  undefined *puVar3;
  
  glBindFramebuffer(0x8d40,0);
  glGetError();
  glBindTexture(0xde1,0);
  glGetError();
  XpTexClutMgr_forceAlphaClearFrameBufferTexture(*(uint *)lift_load(&PTR_g_offscreen_cap_tex_00bc2ba0, 0, 8));
  puVar3 = (decltype(puVar3))lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8);
  puVar2 = (decltype(puVar2))lift_load(&PTR_g_frameBufferInfos_00bc48b8, 0, 8);
  uVar1 = *(uint *)((*(unsigned char **)&PTR_g_frameBufferInfos_00bc48b8) + 0x1c);
  *(undefined **)lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8) = (*(unsigned char **)&PTR_g_frameBufferInfos_00bc48b8) + 0x18;
  XpTexClutMgr_forceAlphaClearFrameBufferTexture(uVar1);
  XpTexClutMgr_forceAlphaClearFrameBufferTexture(*(uint *)(*(long *)puVar3 + 0xc));
  XpTexClutMgr_forceAlphaClearFrameBufferTexture(*(uint *)(*(long *)puVar3 + 0x14));
  uVar1 = *(uint *)(puVar2 + 4);
  *(undefined **)puVar3 = puVar2;
  XpTexClutMgr_forceAlphaClearFrameBufferTexture(uVar1);
  XpTexClutMgr_forceAlphaClearFrameBufferTexture(*(uint *)(*(long *)puVar3 + 0xc));
  XpTexClutMgr_forceAlphaClearFrameBufferTexture(*(uint *)(*(long *)puVar3 + 0x14));
  return;
}


static lift_fn_register lift_reg_xpLibgpu_forceClearFrameBuffers(0x3ebc78UL, (void *)static_cast<void (*)()>(&xpLibgpu_forceClearFrameBuffers));
