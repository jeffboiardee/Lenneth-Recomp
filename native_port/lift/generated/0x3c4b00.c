#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// asBool @ 0x3c4b00

void __thiscall thunk_0x3c4b00(Value *self)

{
  lift_icall((void *)&PTR_asBool_00bb5e10, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c4b00(0x2c4b00UL, (void *)static_cast<void (*)(Value *)>(&thunk_0x3c4b00));
