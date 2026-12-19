#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// EventListener @ 0x3c8cf0

void __thiscall thunk_0x3c8cf0(EventListener *self)

{
  lift_icall((void *)&PTR_EventListener_00bb7f08, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c8cf0(0x2c8cf0UL, (void *)static_cast<void (*)(EventListener *)>(&thunk_0x3c8cf0));
