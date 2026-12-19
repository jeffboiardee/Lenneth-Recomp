#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetViewportByMode @ 0x4ed5cc

/* xpLibgpu_SetViewportByMode(unsigned int) */

void xpLibgpu_SetViewportByMode(uint param_1)

{
  Director *self;
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  if (param_1 == 5) {
    self = (Director *)cocos2d_Director_getInstance();
    cocos2d_Director_setViewport(self);
    glViewport(0,0,0x1000,0x1000);
    glGetError();
    glEnable(0xc11);
    glGetError();
    uVar2 = 0x1000;
    uVar3 = 0x1000;
  }
  else {
    puVar1 = (undefined4 *)(*(undefined4 **)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8));
    if (param_1 == 4) {
      uVar2 = puVar1[4];
      uVar3 = puVar1[5];
    }
    else {
      uVar2 = *puVar1;
      uVar3 = puVar1[1];
    }
    glViewport(0,0,uVar2,uVar3);
    glGetError();
    glEnable(0xc11);
    glGetError();
  }
  glScissor(0,0,uVar2,uVar3);
  glGetError();
  return;
}


static lift_fn_register lift_reg_xpLibgpu_SetViewportByMode(0x3ed5ccUL, (void *)static_cast<void (*)(uint)>(&xpLibgpu_SetViewportByMode));
