#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clear @ 0x3ca5c0

void __thiscall thunk_0x3ca5c0(Value *self)

{
  lift_icall((void *)&PTR_clear_00bb8b70, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ca5c0(0x2ca5c0UL, (void *)static_cast<void (*)(Value *)>(&thunk_0x3ca5c0));
