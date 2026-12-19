#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unbind @ 0x8d6e90

/* cocos2d_Pass_unbind() */

void __thiscall cocos2d_Pass_unbind__0x8d6e90(Pass *self)

{
  cocos2d_RenderState_StateBlock_restore(0);
  cocos2d_VertexAttribBinding_unbind(*(VertexAttribBinding **)(((unsigned char *)self) + 0x50));
  return;
}


static lift_fn_register lift_reg_cocos2d_Pass_unbind(0x7d6e90UL, (void *)static_cast<void (*)(Pass *)>(&cocos2d_Pass_unbind__0x8d6e90));
