#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createStatsLabel @ 0x3c34c0

void __thiscall thunk_0x3c34c0(Director *self)

{
  lift_icall((void *)&PTR_createStatsLabel_00bb52f0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c34c0(0x2c34c0UL, (void *)static_cast<void (*)(Director *)>(&thunk_0x3c34c0));
