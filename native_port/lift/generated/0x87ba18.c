#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bind @ 0x87ba18

/* cocos2d_RenderState_StateBlock_bind() */

void __thiscall cocos2d_RenderState_StateBlock_bind__0x87ba18(StateBlock *self)

{
  cocos2d_RenderState_StateBlock_restore(*(long *)(((unsigned char *)self) + 0x48));
  cocos2d_RenderState_StateBlock_bindNoRestore(self);
  return;
}


static lift_fn_register lift_reg_cocos2d_RenderState_StateBlock_bind(0x77ba18UL, (void *)static_cast<void (*)(StateBlock *)>(&cocos2d_RenderState_StateBlock_bind__0x87ba18));
