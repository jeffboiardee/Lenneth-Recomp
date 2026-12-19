#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SsPartState @ 0x41108c

/* ss_SsPartState_dtor() */

void __thiscall ss_SsPartState_dtor(SsPartState *self)

{
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc2e08) + 0x10;
  return;
}


static lift_fn_register lift_reg_ss_SsPartState_dtor(0x31108cUL, (void *)static_cast<void (*)(SsPartState *)>(&ss_SsPartState_dtor));
