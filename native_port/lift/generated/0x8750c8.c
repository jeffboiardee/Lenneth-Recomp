#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformTexture @ 0x8750c8

/* cocos2d_GLProgramState_setUniformTexture(lift_string const&, cocos2d::Texture2D*) */

void __thiscall
cocos2d_GLProgramState_setUniformTexture(GLProgramState *self,void *param_1,Texture2D *param_2)

{
  uint uVar1;
  
  uVar1 = (decltype(uVar1))Texture2D_getName(param_2);
  setUniformTexture(self,param_1,uVar1);
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgramState_setUniformTexture(0x7750c8UL, (void *)static_cast<void (*)(GLProgramState *, void *, Texture2D *)>(&cocos2d_GLProgramState_setUniformTexture));
