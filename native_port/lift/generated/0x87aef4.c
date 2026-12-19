#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~RenderCommand @ 0x87aef4

/* cocos2d_RenderCommand_dtor() */

void __thiscall cocos2d_RenderCommand_dtor(RenderCommand *self)

{
  return;
}

static lift_fn_register lift_reg_cocos2d_RenderCommand_dtor_77aef4(0x77aef4UL, (void *)static_cast<void (*)(RenderCommand *)>(&cocos2d_RenderCommand_dtor));
