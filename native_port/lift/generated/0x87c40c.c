#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setBlend @ 0x87c40c

/* lift_c_cocos2d_RenderState_StateBlock_setBlend(bool) */

void __thiscall cocos2d_RenderState_StateBlock_setBlend(StateBlock *self,bool param_1) LIFT_C_LABEL("cocos2d_RenderState_StateBlock_setBlend");
/* lift_c_cocos2d_RenderState_StateBlock_setBlend(bool) */

void __thiscall cocos2d_RenderState_StateBlock_setBlend(StateBlock *self,bool param_1)

{
  ulong uVar1;
  
  ((byte *)self)[0x14] = (byte)param_1;
  uVar1 = *(ulong *)(((unsigned char *)self) + 0x48) & 0xfffffffe;
  if (!param_1) {
    uVar1 = *(ulong *)(((unsigned char *)self) + 0x48) | 1;
  }
  *(ulong *)(((unsigned char *)self) + 0x48) = uVar1;
  return;
}

static lift_fn_register lift_reg_cocos2d_RenderState_StateBlock_setBlend_77c40c(0x77c40cUL, (void *)static_cast<void (*)(StateBlock *, bool)>(&cocos2d_RenderState_StateBlock_setBlend));
