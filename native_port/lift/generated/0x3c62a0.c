#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~Event @ 0x3c62a0

void __thiscall thunk_0x3c62a0(Event *self)

{
  lift_icall((void *)&PTR__Event_00bb69e0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c62a0(0x2c62a0UL, (void *)static_cast<void (*)(Event *)>(&thunk_0x3c62a0));
