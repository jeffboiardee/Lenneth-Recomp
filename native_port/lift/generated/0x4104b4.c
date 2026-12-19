#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// count @ 0x4104b4

/* ss_SsEffectRenderParticle_count() */

void __thiscall ss_SsEffectRenderParticle_count(SsEffectRenderParticle *self)

{
  long lVar1;
  
  lVar1 = *(long *)(((unsigned char *)self) + 0x58);
  if (lVar1 != 0) {
    *(long *)(lVar1 + 0xf8) = *(long *)(lVar1 + 0xf8) + 1;
  }
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderParticle_count(0x3104b4UL, (void *)static_cast<void (*)(SsEffectRenderParticle *)>(&ss_SsEffectRenderParticle_count));
