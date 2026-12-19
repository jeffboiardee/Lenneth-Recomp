#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isCompressed @ 0x3c5040

void __thiscall thunk_0x3c5040(Image *self)

{
  lift_icall((void *)&PTR_isCompressed_00bb60b0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c5040(0x2c5040UL, (void *)static_cast<void (*)(Image *)>(&thunk_0x3c5040));
