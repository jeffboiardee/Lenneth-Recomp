#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setNextScene @ 0x3ce3b0

void __thiscall thunk_0x3ce3b0(Director *self)

{
  lift_icall((void *)&PTR_setNextScene_00bbaa68, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ce3b0(0x2ce3b0UL, (void *)static_cast<void (*)(Director *)>(&thunk_0x3ce3b0));
