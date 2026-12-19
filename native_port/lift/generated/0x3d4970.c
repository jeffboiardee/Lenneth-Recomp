#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bindNoRestore @ 0x3d4970

void __thiscall thunk_0x3d4970(StateBlock *self)

{
  lift_icall((void *)&PTR_bindNoRestore_00bbdd48, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d4970(0x2d4970UL, (void *)static_cast<void (*)(StateBlock *)>(&thunk_0x3d4970));
