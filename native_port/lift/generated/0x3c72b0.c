#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// showStats @ 0x3c72b0

void __thiscall thunk_0x3c72b0(Director *self)

{
  lift_icall((void *)&PTR_showStats_00bb71e8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c72b0(0x2c72b0UL, (void *)static_cast<void (*)(Director *)>(&thunk_0x3c72b0));
