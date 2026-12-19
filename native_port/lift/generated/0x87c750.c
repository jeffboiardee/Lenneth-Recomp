#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setBlendDst @ 0x87c750

/* lift_c_cocos2d_RenderState_StateBlock_setBlendDst(cocos2d::RenderState::Blend) */

void __thiscall cocos2d_RenderState_StateBlock_setBlendDst(StateBlock *self,int param_2) LIFT_C_LABEL("cocos2d_RenderState_StateBlock_setBlendDst");
/* lift_c_cocos2d_RenderState_StateBlock_setBlendDst(cocos2d::RenderState::Blend) */

void __thiscall cocos2d_RenderState_StateBlock_setBlendDst(StateBlock *self,int param_2)

{
  ulong uVar1;
  
  *(int *)(((unsigned char *)self) + 0x1c) = param_2;
  uVar1 = *(ulong *)(((unsigned char *)self) + 0x48) & 0xfffffffd;
  if (*(int *)(((unsigned char *)self) + 0x18) != 1 || param_2 != 0) {
    uVar1 = *(ulong *)(((unsigned char *)self) + 0x48) | 2;
  }
  *(ulong *)(((unsigned char *)self) + 0x48) = uVar1;
  return;
}

static lift_fn_register lift_reg_cocos2d_RenderState_StateBlock_setBlendDst_77c750(0x77c750UL, (void *)static_cast<void (*)(StateBlock *, int)>(&cocos2d_RenderState_StateBlock_setBlendDst));
