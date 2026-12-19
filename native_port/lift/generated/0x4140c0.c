#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setLoop @ 0x4140c0

/* ss_SsEffectRenderV2_setLoop(bool) */

void __thiscall ss_SsEffectRenderV2_setLoop(SsEffectRenderV2 *self,bool param_1)

{
  ((unsigned char *)self)[0x83] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_setLoop(0x3140c0UL, (void *)static_cast<void (*)(SsEffectRenderV2 *, bool)>(&ss_SsEffectRenderV2_setLoop));
