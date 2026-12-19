#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// count @ 0x4104a8

/* ss_SsEffectRenderEmitter_count() */

void __thiscall ss_SsEffectRenderEmitter_count(SsEffectRenderEmitter *self)

{
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderEmitter_count(0x3104a8UL, (void *)static_cast<void (*)(SsEffectRenderEmitter *)>(&ss_SsEffectRenderEmitter_count));
