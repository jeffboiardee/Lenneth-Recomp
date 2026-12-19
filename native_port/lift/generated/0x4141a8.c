#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SsEffectEmitter @ 0x4141a8

/* ss_SsEffectEmitter_dtor() */

void __thiscall ss_SsEffectEmitter_dtor__0x4141a8(SsEffectEmitter *self)

{
  ss_SsEffectEmitter_dtor(self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_ss_SsEffectEmitter_dtor__0x4141a8(0x3141a8UL, (void *)static_cast<void (*)(SsEffectEmitter *)>(&ss_SsEffectEmitter_dtor__0x4141a8));
