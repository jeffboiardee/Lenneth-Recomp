#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bind @ 0x3c46c0

void __thiscall thunk_0x3c46c0(StateBlock *self)

{
  lift_icall((void *)&PTR_bind_00bb5bf0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c46c0(0x2c46c0UL, (void *)static_cast<void (*)(StateBlock *)>(&thunk_0x3c46c0));
