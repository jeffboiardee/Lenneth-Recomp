#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~Value @ 0x3c8200

void __thiscall thunk_0x3c8200(Value *self)

{
  lift_icall((void *)&PTR__Value_00bb7990, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c8200(0x2c8200UL, (void *)static_cast<void (*)(Value *)>(&thunk_0x3c8200));
