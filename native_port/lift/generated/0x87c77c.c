#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setCullFace @ 0x87c77c

/* cocos2d_RenderState_StateBlock_setCullFace(bool) */

void __thiscall cocos2d_RenderState_StateBlock_setCullFace(StateBlock *self,bool param_1)

{
  ulong uVar1;
  
  ((byte *)self)[0xc] = (byte)param_1;
  uVar1 = *(ulong *)(((unsigned char *)self) + 0x48) | 4;
  if (!param_1) {
    uVar1 = *(ulong *)(((unsigned char *)self) + 0x48) & 0xfffffffb;
  }
  *(ulong *)(((unsigned char *)self) + 0x48) = uVar1;
  return;
}


static lift_fn_register lift_reg_cocos2d_RenderState_StateBlock_setCullFace(0x77c77cUL, (void *)static_cast<void (*)(StateBlock *, bool)>(&cocos2d_RenderState_StateBlock_setCullFace));
