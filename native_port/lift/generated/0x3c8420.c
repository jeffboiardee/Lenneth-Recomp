#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Node @ 0x3c8420

void __thiscall thunk_0x3c8420(Node *self)

{
  lift_icall((void *)&PTR_Node_00bb7aa0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c8420(0x2c8420UL, (void *)static_cast<void (*)(Node *)>(&thunk_0x3c8420));
