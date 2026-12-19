#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ActionManager @ 0x3b7a60

void __thiscall thunk_0x3b7a60(ActionManager *self)

{
  lift_icall((void *)&PTR_ActionManager_00baf5c0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b7a60(0x2b7a60UL, (void *)static_cast<void (*)(ActionManager *)>(&thunk_0x3b7a60));
