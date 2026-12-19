#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~Event @ 0x83fdc4

/* thunk_0x83fdc4() */

void __thiscall thunk_0x83fdc4(Event *self)

{
  lift_icall((void *)&PTR__Ref_00bbe498, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x83fdc4(0x73fdc4UL, (void *)static_cast<void (*)(Event *)>(&thunk_0x83fdc4));
