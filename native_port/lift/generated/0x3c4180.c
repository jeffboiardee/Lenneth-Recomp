#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// EventDispatcher @ 0x3c4180

void __thiscall thunk_0x3c4180(EventDispatcher *self)

{
  lift_icall((void *)&PTR_EventDispatcher_00bb5950, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c4180(0x2c4180UL, (void *)static_cast<void (*)(EventDispatcher *)>(&thunk_0x3c4180));
