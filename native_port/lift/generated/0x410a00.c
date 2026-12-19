#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SsEffectRenderAtom @ 0x410a00

/* thunk_0x410a00() */

void __thiscall thunk_0x410a00(SsEffectRenderAtom *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x410a00(0x310a00UL, (void *)static_cast<void (*)(SsEffectRenderAtom *)>(&thunk_0x410a00));
