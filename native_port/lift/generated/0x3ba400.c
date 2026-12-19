#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Scheduler @ 0x3ba400

void __thiscall thunk_0x3ba400(Scheduler *self)

{
  lift_icall((void *)&PTR_Scheduler_00bb0a90, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ba400(0x2ba400UL, (void *)static_cast<void (*)(Scheduler *)>(&thunk_0x3ba400));
