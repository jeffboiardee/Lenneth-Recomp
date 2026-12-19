#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~Value @ 0x858790

/* thunk_0x858790() */

void __thiscall thunk_0x858790(Value *self)

{
  lift_icall((void *)&PTR_clear_00bb8b70, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x858790(0x758790UL, (void *)static_cast<void (*)(Value *)>(&thunk_0x858790));
