#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDepthTest @ 0x87e838

/* cocos2d_Renderer_setDepthTest(bool) */

void __thiscall cocos2d_Renderer_setDepthTest(Renderer *self,bool param_1)

{
  undefined *puVar1;
  
  if (param_1) {
    glClearDepthf(0x3f800000);
    glEnable(0xb71);
    glDepthFunc(0x203);
    puVar1 = (decltype(puVar1))lift_load(&PTR__defaultState_00bc15e8, 0, 8);
    cocos2d_RenderState_StateBlock_setDepthTest(*(StateBlock **)lift_load(&PTR__defaultState_00bc15e8, 0, 8),true);
    cocos2d_RenderState_StateBlock_setDepthFunction(*(StateBlock **)puVar1,0x203);
  }
  else {
    glDisable(0xb71);
    cocos2d_RenderState_StateBlock_setDepthTest(*(StateBlock **)lift_load(&PTR__defaultState_00bc15e8, 0, 8),false);
  }
  ((byte *)self)[0x1b00b1] = (byte)param_1;
  return;
}


static lift_fn_register lift_reg_cocos2d_Renderer_setDepthTest(0x77e838UL, (void *)static_cast<void (*)(Renderer *, bool)>(&cocos2d_Renderer_setDepthTest));
