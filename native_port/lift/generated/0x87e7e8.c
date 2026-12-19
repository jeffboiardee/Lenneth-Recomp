#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clear @ 0x87e7e8

/* cocos2d_Renderer_clear() */

void __thiscall cocos2d_Renderer_clear__0x87e7e8(Renderer *self)

{
  glDepthMask(1);
  glClearColor(*(undefined4 *)self,*(undefined4 *)(((unsigned char *)self) + 4),*(undefined4 *)(((unsigned char *)self) + 8),
               *(undefined4 *)(((unsigned char *)self) + 0xc));
  glClear(0x4100);
  glDepthMask(0);
  cocos2d_RenderState_StateBlock_setDepthWrite(*(StateBlock **)lift_load(&PTR__defaultState_00bc15e8, 0, 8),false);
  return;
}


static lift_fn_register lift_reg_cocos2d_Renderer_clear(0x77e7e8UL, (void *)static_cast<void (*)(Renderer *)>(&cocos2d_Renderer_clear__0x87e7e8));
