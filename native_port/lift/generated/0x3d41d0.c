#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~EventListener @ 0x3d41d0

void __thiscall thunk_0x3d41d0(EventListener *self)

{
  lift_icall((void *)&PTR__EventListener_00bbd978, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d41d0(0x2d41d0UL, (void *)static_cast<void (*)(EventListener *)>(&thunk_0x3d41d0));
