#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setLoop @ 0x410468

/* ss_SsEffectRenderer_setLoop(bool) */

void __thiscall ss_SsEffectRenderer_setLoop(SsEffectRenderer *self,bool param_1)

{
  ((unsigned char *)self)[0x12] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderer_setLoop(0x310468UL, (void *)static_cast<void (*)(SsEffectRenderer *, bool)>(&ss_SsEffectRenderer_setLoop));
