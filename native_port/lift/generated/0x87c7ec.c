#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDepthTest @ 0x87c7ec

/* lift_c_cocos2d_RenderState_StateBlock_setDepthTest(bool) */

void __thiscall cocos2d_RenderState_StateBlock_setDepthTest(StateBlock *self,bool param_1) LIFT_C_LABEL("cocos2d_RenderState_StateBlock_setDepthTest");
/* lift_c_cocos2d_RenderState_StateBlock_setDepthTest(bool) */

void __thiscall cocos2d_RenderState_StateBlock_setDepthTest(StateBlock *self,bool param_1)

{
  ulong uVar1;
  
  ((byte *)self)[0xd] = (byte)param_1;
  uVar1 = *(ulong *)(((unsigned char *)self) + 0x48) & 0xfffffff7;
  if (!param_1) {
    uVar1 = *(ulong *)(((unsigned char *)self) + 0x48) | 8;
  }
  *(ulong *)(((unsigned char *)self) + 0x48) = uVar1;
  return;
}

static lift_fn_register lift_reg_cocos2d_RenderState_StateBlock_setDepthTest_77c7ec(0x77c7ecUL, (void *)static_cast<void (*)(StateBlock *, bool)>(&cocos2d_RenderState_StateBlock_setDepthTest));
