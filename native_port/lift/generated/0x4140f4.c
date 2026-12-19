#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setFrame @ 0x4140f4

/* ss_SsEffectRenderV2_setFrame(float) */

void __thiscall ss_SsEffectRenderV2_setFrame(SsEffectRenderV2 *self,float param_1)

{
  *(float *)(((unsigned char *)self) + 0x58) = param_1;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_setFrame(0x3140f4UL, (void *)static_cast<void (*)(SsEffectRenderV2 *, float)>(&ss_SsEffectRenderV2_setFrame));
