#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clear @ 0x3bb9a0

void __thiscall thunk_0x3bb9a0(AutoreleasePool *self)

{
  lift_icall((void *)&PTR_clear_00bb1560, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bb9a0(0x2bb9a0UL, (void *)static_cast<void (*)(AutoreleasePool *)>(&thunk_0x3bb9a0));
