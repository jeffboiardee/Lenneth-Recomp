#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// forceAlphaClearFrameBufferTexture @ 0x4e9b9c

/* XpTexClutMgr_forceAlphaClearFrameBufferTexture(unsigned int) */

void XpTexClutMgr_forceAlphaClearFrameBufferTexture(uint param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined *puVar3;
  void *__s;
  
  puVar3 = (decltype(puVar3))lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
  if (param_1 == 0) {
    return;
  }
  __s = *(void **)(*(long *)(*(unsigned char **)&PTR_s_instance__00bc2508) + 0xf4c28);
  memset(__s,0,(ulong)(uint)((*(int **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8))[1] *
                            **(int **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8)) << 2);
  uVar1 = **(undefined4 **)puVar3;
  uVar2 = (*(undefined4 **)puVar3)[1];
  glActiveTexture(0x84c0);
  glGetError();
  glBindTexture(0xde1,param_1);
  glGetError();
  glTexSubImage2D(0xde1,0,0,0,uVar1,uVar2,0x1908,0x1401,__s);
  glGetError();
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_forceAlphaClearFrameBufferTexture(0x3e9b9cUL, (void *)static_cast<void (*)(uint)>(&XpTexClutMgr_forceAlphaClearFrameBufferTexture));
