#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDepthFunction @ 0x87c83c

/* lift_c_cocos2d_RenderState_StateBlock_setDepthFunction(cocos2d::RenderState::DepthFunction) */

void __thiscall cocos2d_RenderState_StateBlock_setDepthFunction(StateBlock *self,int param_2) LIFT_C_LABEL("cocos2d_RenderState_StateBlock_setDepthFunction");
/* lift_c_cocos2d_RenderState_StateBlock_setDepthFunction(cocos2d::RenderState::DepthFunction) */

void __thiscall cocos2d_RenderState_StateBlock_setDepthFunction(StateBlock *self,int param_2)

{
  ulong uVar1;
  
  *(int *)(((unsigned char *)self) + 0x10) = param_2;
  uVar1 = *(ulong *)(((unsigned char *)self) + 0x48) & 0xffffffdf;
  if (param_2 != 0x201) {
    uVar1 = *(ulong *)(((unsigned char *)self) + 0x48) | 0x20;
  }
  *(ulong *)(((unsigned char *)self) + 0x48) = uVar1;
  return;
}

static lift_fn_register lift_reg_cocos2d_RenderState_StateBlock_setDepthFunction_77c83c(0x77c83cUL, (void *)static_cast<void (*)(StateBlock *, int)>(&cocos2d_RenderState_StateBlock_setDepthFunction));
