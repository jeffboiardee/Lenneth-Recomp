#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Init @ 0x4ece54

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* xpLibgpu_Init() */

extern "C" XpTexClutMgr_Impl *XpTexClutMgr_Create(void);
extern "C" void *malloc_align(unsigned long, unsigned long);

extern "C" void xpLibgpu_Init__0x4ece54(void)

{
  uint uVar1;
  long lVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  long lVar8;
  Texture2D *pTVar9;
  long *plVar10;
  uint *puVar11;
  undefined4 local_4c;
  long local_48;
  
  puVar3 = (decltype(puVar3))lift_load(&PTR_g_VramMan_00bbfef0, 0, 8);
  lVar2 = tpidr_el0;
  local_48 = *(long *)(lVar2 + 0x28);
  *(undefined8 *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 8) = 0;
  *(undefined8 *)puVar3 = 0;
  *(undefined8 *)(puVar3 + 0x18) = 0;
  *(undefined8 *)(puVar3 + 0x10) = 0;
  uVar7 = (decltype(uVar7))XpTexClutMgr_Create();
  lVar8 = (decltype(lVar8))lift_load(&DAT_00c26108, 0, 8);
  *(uint32_t *)&DAT_00c26118 = (uint32_t)(0);
  *(undefined8 *)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) = uVar7;
  if (lVar8 == 0) {
    lVar8 = (decltype(lVar8))malloc_align(0x200000,0x10);
    *(uint64_t *)&DAT_00c26108 = (uint64_t)(lVar8);
  }
  puVar4 = (decltype(puVar4))lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8);
  uVar1 = *(uint *)(puVar3 + 4);
  *(uint64_t *)&DAT_00c26110 = (uint64_t)(lVar8);
  *(undefined4 *)((*(unsigned char **)&PTR_g_xpDEnv_00bc38b8) + 0x28) = 2;
  puVar4[0x32] = 0xff;
  *(undefined4 *)puVar3 = 1;
  *(uint *)(puVar3 + 4) = uVar1 | 0x10;
  uVar7 = (decltype(uVar7))lift_load(&_DAT_009e9bf0, 0, 8);
  if ((uVar1 >> 3 & 1) == 0) {
    uVar6 = 1;
    *(undefined8 *)(puVar3 + 0x18) = lift_load(&_UNK_009e9bf8, 0, 8);
    *(undefined8 *)(puVar3 + 0x10) = uVar7;
  }
  else {
    uVar6 = 4;
  }
  *(undefined4 *)(puVar3 + 8) = uVar6;
  xpLibgpu_setGuColor(0xffffffff);
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_instance_00bc0fd0, 0, 8);
  pTVar9 = (Texture2D *)lift_icall((void *)(**(long **)((*(unsigned char **)&PTR_s_instance_00bc0fd0) + 8) + 0x538), *(long **)((*(unsigned char **)&PTR_s_instance_00bc0fd0) + 8));
  uVar6 = (decltype(uVar6))cocos2d_Texture2D_getName(pTVar9);
  puVar5 = (decltype(puVar5))lift_load(&PTR_g_frameBufferInfos_00bc48b8, 0, 8);
  local_4c = 0;
  *(undefined4 *)((*(unsigned char **)&PTR_g_frameBufferInfos_00bc48b8) + 4) = uVar6;
  glGenFramebuffers(1,&local_4c);
  glGetError();
  glBindFramebuffer(0x8d40,local_4c);
  glGetError();
  glFramebufferTexture2D(0x8d40,0x8ce0,0xde1,uVar6,0);
  glGetError();
  glBindFramebuffer(0x8d40,0);
  glGetError();
  puVar3 = (decltype(puVar3))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
  *(undefined4 *)puVar5 = local_4c;
  uVar6 = (decltype(uVar6))XpTexClutMgr_createFrameBufferTexture(**(uint **)puVar3,(*(uint **)puVar3)[1],0);
  *(undefined4 *)(puVar5 + 0xc) = uVar6;
  local_4c = 0;
  glGenFramebuffers(1,&local_4c);
  glGetError();
  glBindFramebuffer(0x8d40,local_4c);
  glGetError();
  glFramebufferTexture2D(0x8d40,0x8ce0,0xde1,uVar6,0);
  glGetError();
  glBindFramebuffer(0x8d40,0);
  glGetError();
  puVar11 = (uint *)(*(uint **)puVar3);
  *(undefined4 *)(puVar5 + 8) = local_4c;
  uVar6 = (decltype(uVar6))XpTexClutMgr_createFrameBufferTexture(*puVar11,puVar11[1],0);
  *(undefined4 *)(puVar5 + 0x14) = uVar6;
  local_4c = 0;
  glGenFramebuffers(1,&local_4c);
  glGetError();
  glBindFramebuffer(0x8d40,local_4c);
  glGetError();
  glFramebufferTexture2D(0x8d40,0x8ce0,0xde1,uVar6,0);
  glGetError();
  glBindFramebuffer(0x8d40,0);
  glGetError();
  plVar10 = (long *)(*(long **)(puVar4 + 0x10));
  *(undefined4 *)(puVar5 + 0x10) = local_4c;
  pTVar9 = (Texture2D *)lift_icall((void *)(*plVar10 + 0x538), (void *)plVar10);
  uVar6 = (decltype(uVar6))cocos2d_Texture2D_getName(pTVar9);
  *(undefined4 *)(puVar5 + 0x1c) = uVar6;
  local_4c = 0;
  glGenFramebuffers(1,&local_4c);
  glGetError();
  glBindFramebuffer(0x8d40,local_4c);
  glGetError();
  glFramebufferTexture2D(0x8d40,0x8ce0,0xde1,uVar6,0);
  glGetError();
  glBindFramebuffer(0x8d40,0);
  glGetError();
  puVar11 = (uint *)(*(uint **)puVar3);
  *(undefined4 *)(puVar5 + 0x18) = local_4c;
  uVar6 = (decltype(uVar6))XpTexClutMgr_createFrameBufferTextureBPP32(*puVar11,puVar11[1],0);
  *(undefined4 *)(puVar5 + 0x24) = uVar6;
  local_4c = 0;
  glGenFramebuffers(1,&local_4c);
  glGetError();
  glBindFramebuffer(0x8d40,local_4c);
  glGetError();
  glFramebufferTexture2D(0x8d40,0x8ce0,0xde1,uVar6,0);
  glGetError();
  glBindFramebuffer(0x8d40,0);
  glGetError();
  puVar11 = (uint *)(*(uint **)puVar3);
  *(undefined4 *)(puVar5 + 0x20) = local_4c;
  uVar6 = (decltype(uVar6))XpTexClutMgr_createFrameBufferTextureBPP32(*puVar11,puVar11[1],0);
  *(undefined4 *)(puVar5 + 0x2c) = uVar6;
  local_4c = 0;
  glGenFramebuffers(1,&local_4c);
  glGetError();
  glBindFramebuffer(0x8d40,local_4c);
  glGetError();
  glFramebufferTexture2D(0x8d40,0x8ce0,0xde1,uVar6,0);
  glGetError();
  glBindFramebuffer(0x8d40,0);
  glGetError();
  puVar4 = (decltype(puVar4))lift_load(&PTR_g_frameBufferCur_00bc5ef8, 0, 8);
  puVar11 = (uint *)(*(uint **)puVar3);
  *(undefined4 *)(puVar5 + 0x28) = local_4c;
  *(undefined **)puVar4 = puVar5;
  uVar6 = (decltype(uVar6))XpTexClutMgr_createFrameBufferTextureBPP24(*puVar11,puVar11[1],0);
  local_4c = 0;
  *(undefined4 *)lift_load(&PTR_g_offscreen_cap_tex_00bc2ba0, 0, 8) = uVar6;
  glGenFramebuffers(1,&local_4c);
  glGetError();
  glBindFramebuffer(0x8d40,local_4c);
  glGetError();
  glFramebufferTexture2D(0x8d40,0x8ce0,0xde1,uVar6,0);
  glGetError();
  glBindFramebuffer(0x8d40,0);
  glGetError();
  *(undefined4 *)lift_load(&PTR_g_offscreen_cap_fbo_00bc46f0, 0, 8) = local_4c;
  glBindTexture(0xde1,0);
  glGetError();
  if (*(long *)(lVar2 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_xpLibgpu_Init(0x3ece54UL, (void *)static_cast<void (*)()>(&xpLibgpu_Init__0x4ece54));
