#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// cleanToRemovedListeners @ 0x3d5dd0

void __thiscall thunk_0x3d5dd0(EventDispatcher *self)

{
  lift_icall((void *)&PTR_cleanToRemovedListeners_00bbe778, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d5dd0(0x2d5dd0UL, (void *)static_cast<void (*)(EventDispatcher *)>(&thunk_0x3d5dd0));
