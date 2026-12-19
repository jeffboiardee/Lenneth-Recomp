#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SsEffectRenderAtom @ 0x4109fc

/* ss_SsEffectRenderAtom_dtor() */

void __thiscall ss_SsEffectRenderAtom_dtor(SsEffectRenderAtom *self)

{
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderAtom_dtor(0x3109fcUL, (void *)static_cast<void (*)(SsEffectRenderAtom *)>(&ss_SsEffectRenderAtom_dtor));
