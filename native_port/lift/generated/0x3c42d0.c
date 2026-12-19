#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// restartDirector @ 0x3c42d0

void __thiscall thunk_0x3c42d0(Director *self)

{
  lift_icall((void *)&PTR_restartDirector_00bb59f8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c42d0(0x2c42d0UL, (void *)static_cast<void (*)(Director *)>(&thunk_0x3c42d0));
