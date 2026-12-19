#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setSeed @ 0x4140e4

/* ss_SsEffectRenderV2_setSeed(unsigned int) */

void __thiscall ss_SsEffectRenderV2_setSeed(SsEffectRenderV2 *self,uint param_1)

{
  *(uint *)(((unsigned char *)self) + 0x40) = param_1 * 0x1d95;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_setSeed(0x3140e4UL, (void *)static_cast<void (*)(SsEffectRenderV2 *, uint)>(&ss_SsEffectRenderV2_setSeed));
