#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// pause @ 0x41045c

/* ss_SsEffectRenderer_pause() */

void __thiscall ss_SsEffectRenderer_pause(SsEffectRenderer *self)

{
  *(unsigned char *)((char *)((unsigned char *)self) + 0x11) = 0x1;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderer_pause(0x31045cUL, (void *)static_cast<void (*)(SsEffectRenderer *)>(&ss_SsEffectRenderer_pause));
