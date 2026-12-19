#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// restoreRenderState @ 0x87cdd8

/* cocos2d_RenderQueue_restoreRenderState() */

void __thiscall cocos2d_RenderQueue_restoreRenderState__0x87cdd8(RenderQueue *self)

{
  unsigned char RVar1;
  undefined *puVar2;
  
  RVar1 = ((unsigned char *)self)[0x78];
  if (RVar1 == (unsigned char)0x0) {
    glDisable(0xb44);
  }
  else {
    glEnable(0xb44);
  }
  puVar2 = (decltype(puVar2))lift_load(&PTR__defaultState_00bc15e8, 0, 8);
  cocos2d_RenderState_StateBlock_setCullFace(*(StateBlock **)lift_load(&PTR__defaultState_00bc15e8, 0, 8),RVar1 != (unsigned char)0x0);
  RVar1 = ((unsigned char *)self)[0x79];
  if (RVar1 == (unsigned char)0x0) {
    glDisable(0xb71);
  }
  else {
    glEnable(0xb71);
  }
  cocos2d_RenderState_StateBlock_setDepthTest(*(StateBlock **)puVar2,RVar1 != (unsigned char)0x0);
  glDepthMask(((unsigned char *)self)[0x7a]);
  cocos2d_RenderState_StateBlock_setDepthWrite(*(StateBlock **)puVar2,(bool)((unsigned char *)self)[0x79]);
  return;
}


static lift_fn_register lift_reg_cocos2d_RenderQueue_restoreRenderState(0x77cdd8UL, (void *)static_cast<void (*)(RenderQueue *)>(&cocos2d_RenderQueue_restoreRenderState__0x87cdd8));
