#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// execute @ 0x3b8820

void __thiscall thunk_0x3b8820(MeshCommand *self)

{
  lift_icall((void *)&PTR_execute_00bafca0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b8820(0x2b8820UL, (void *)static_cast<void (*)(MeshCommand *)>(&thunk_0x3b8820));
