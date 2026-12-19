#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SSRenderTexture @ 0x40ae90

/* ss_SSRenderTexture_dtor() */

void __thiscall ss_SSRenderTexture_dtor(SSRenderTexture *self)

{
  cocos2d_RenderTexture_dtor((RenderTexture *)self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_ss_SSRenderTexture_dtor(0x30ae90UL, (void *)static_cast<void (*)(SSRenderTexture *)>(&ss_SSRenderTexture_dtor));
