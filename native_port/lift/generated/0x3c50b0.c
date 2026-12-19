#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// execute @ 0x3c50b0

void __thiscall thunk_0x3c50b0(PrimitiveCommand *self)

{
  lift_icall((void *)&PTR_execute_00bb60e8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c50b0(0x2c50b0UL, (void *)static_cast<void (*)(PrimitiveCommand *)>(&thunk_0x3c50b0));
