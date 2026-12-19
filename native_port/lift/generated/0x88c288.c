#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0088c288 @ 0x88c288

void FUN_0088c288(int param_1,int param_2) LIFT_C_LABEL("FUN_0088c288");
void FUN_0088c288(int param_1,int param_2)

{
  undefined *puVar1;
  
  if ((param_1 == 1) && (param_2 == 0)) {
    glDisable(0xbe2);
    cocos2d_RenderState_StateBlock_setBlend(*(StateBlock **)lift_load(&PTR__defaultState_00bc15e8, 0, 8),false);
    return;
  }
  glEnable(0xbe2);
  glBlendFunc(param_1,param_2);
  puVar1 = (decltype(puVar1))lift_load(&PTR__defaultState_00bc15e8, 0, 8);
  cocos2d_RenderState_StateBlock_setBlend(*(StateBlock **)lift_load(&PTR__defaultState_00bc15e8, 0, 8),true);
  cocos2d_RenderState_StateBlock_setBlendSrc(*(StateBlock **)puVar1,param_1);
  cocos2d_RenderState_StateBlock_setBlendDst(*(StateBlock **)puVar1,param_2);
  return;
}


static lift_fn_register lift_reg_FUN_0088c288(0x78c288UL, (void *)static_cast<void (*)(int, int)>(&FUN_0088c288));
