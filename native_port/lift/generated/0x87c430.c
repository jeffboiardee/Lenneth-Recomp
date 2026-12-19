#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setBlendSrc @ 0x87c430

/* lift_c_cocos2d_RenderState_StateBlock_setBlendSrc(cocos2d::RenderState::Blend) */

void __thiscall cocos2d_RenderState_StateBlock_setBlendSrc(StateBlock *self,int param_2) LIFT_C_LABEL("cocos2d_RenderState_StateBlock_setBlendSrc");
/* lift_c_cocos2d_RenderState_StateBlock_setBlendSrc(cocos2d::RenderState::Blend) */

void __thiscall cocos2d_RenderState_StateBlock_setBlendSrc(StateBlock *self,int param_2)

{
  *(int *)(((unsigned char *)self) + 0x18) = param_2;
  if ((param_2 == 1) && (*(int *)(((unsigned char *)self) + 0x1c) == 0)) {
    *(ulong *)(((unsigned char *)self) + 0x48) = *(ulong *)(((unsigned char *)self) + 0x48) & 0xfffffffd;
    return;
  }
  *(ulong *)(((unsigned char *)self) + 0x48) = *(ulong *)(((unsigned char *)self) + 0x48) | 2;
  return;
}

static lift_fn_register lift_reg_cocos2d_RenderState_StateBlock_setBlendSrc_77c430(0x77c430UL, (void *)static_cast<void (*)(StateBlock *, int)>(&cocos2d_RenderState_StateBlock_setBlendSrc));
