#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Value @ 0x3c3f40

void __thiscall thunk_0x3c3f40(Value *self)

{
  lift_icall((void *)&PTR_Value_00bb5830, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c3f40(0x2c3f40UL, (void *)static_cast<void (*)(Value *)>(&thunk_0x3c3f40));
