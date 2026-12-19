#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SsEffectRenderEmitter @ 0x41047c

/* ss_SsEffectRenderEmitter_dtor() */

void __thiscall ss_SsEffectRenderEmitter_dtor__0x41047c(SsEffectRenderEmitter *self)

{
  ss_SsEffectRenderEmitter_dtor(self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderEmitter_dtor__0x41047c(0x31047cUL, (void *)static_cast<void (*)(SsEffectRenderEmitter *)>(&ss_SsEffectRenderEmitter_dtor__0x41047c));
