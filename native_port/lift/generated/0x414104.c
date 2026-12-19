#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setParentAnimeState @ 0x414104

/* ss_SsEffectRenderV2_setParentAnimeState(SsPartState*) */

void __thiscall
ss_SsEffectRenderV2_setParentAnimeState(SsEffectRenderV2 *self,SsPartState *param_1)

{
  *(SsPartState **)(((unsigned char *)self) + 0x78) = param_1;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_setParentAnimeState(0x314104UL, (void *)static_cast<void (*)(SsEffectRenderV2 *, SsPartState *)>(&ss_SsEffectRenderV2_setParentAnimeState));
