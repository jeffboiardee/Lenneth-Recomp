#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// execute @ 0x3c1ad0

void __thiscall thunk_0x3c1ad0(BatchCommand *self)

{
  lift_icall((void *)&PTR_execute_00bb45f8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c1ad0(0x2c1ad0UL, (void *)static_cast<void (*)(BatchCommand *)>(&thunk_0x3c1ad0));
