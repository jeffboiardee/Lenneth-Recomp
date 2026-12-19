#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// genarate @ 0x410a04

/* ss_SsEffectRenderAtom_genarate(SsEffectRenderer*) */

undefined8 ss_SsEffectRenderAtom_genarate(SsEffectRenderer *param_1)

{
  return 1;
}


static lift_fn_register lift_reg_ss_SsEffectRenderAtom_genarate(0x310a04UL, (void *)static_cast<undefined8 (*)(SsEffectRenderer *)>(&ss_SsEffectRenderAtom_genarate));
