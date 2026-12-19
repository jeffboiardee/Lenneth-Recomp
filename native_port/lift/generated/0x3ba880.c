#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateListeners @ 0x3ba880

void __thiscall thunk_0x3ba880(EventDispatcher *self,Event *param_1)

{
  lift_icall((void *)&PTR_updateListeners_00bb0cd0, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ba880(0x2ba880UL, (void *)static_cast<void (*)(EventDispatcher *, Event *)>(&thunk_0x3ba880));
