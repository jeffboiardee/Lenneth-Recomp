#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDepthWrite @ 0x87c814

/* lift_c_cocos2d_RenderState_StateBlock_setDepthWrite(bool) */

void __thiscall cocos2d_RenderState_StateBlock_setDepthWrite(StateBlock *self,bool param_1) LIFT_C_LABEL("cocos2d_RenderState_StateBlock_setDepthWrite");
/* lift_c_cocos2d_RenderState_StateBlock_setDepthWrite(bool) */

void __thiscall cocos2d_RenderState_StateBlock_setDepthWrite(StateBlock *self,bool param_1)

{
  ulong uVar1;
  
  ((byte *)self)[0xe] = (byte)param_1;
  uVar1 = *(ulong *)(((unsigned char *)self) + 0x48) | 0x10;
  if (!param_1) {
    uVar1 = *(ulong *)(((unsigned char *)self) + 0x48) & 0xffffffef;
  }
  *(ulong *)(((unsigned char *)self) + 0x48) = uVar1;
  return;
}

static lift_fn_register lift_reg_cocos2d_RenderState_StateBlock_setDepthWrite_77c814(0x77c814UL, (void *)static_cast<void (*)(StateBlock *, bool)>(&cocos2d_RenderState_StateBlock_setDepthWrite));
