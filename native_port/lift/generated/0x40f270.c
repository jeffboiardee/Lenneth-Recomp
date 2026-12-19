#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// particleDeleteAll @ 0x40f270

/* ss_particleDeleteAll(SsEffectRenderAtom*) */

undefined8 ss_particleDeleteAll(SsEffectRenderAtom *param_1)

{
  if (param_1 != (SsEffectRenderAtom *)0x0) {
    lift_icall((void *)(*(long *)((unsigned char *)param_1) + 8), param_1);
  }
  return 1;
}


static lift_fn_register lift_reg_ss_particleDeleteAll(0x30f270UL, (void *)static_cast<undefined8 (*)(SsEffectRenderAtom *)>(&ss_particleDeleteAll));
