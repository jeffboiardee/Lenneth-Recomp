#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unscheduleAll @ 0x3b9060

void __thiscall thunk_0x3b9060(Scheduler *self)

{
  lift_icall((void *)&PTR_unscheduleAll_00bb00c0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b9060(0x2b9060UL, (void *)static_cast<void (*)(Scheduler *)>(&thunk_0x3b9060));
