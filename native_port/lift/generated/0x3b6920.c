#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// forceAddEventListener @ 0x3b6920

void __thiscall
thunk_0x3b6920(EventDispatcher *self,EventListener *param_1)

{
  lift_icall((void *)&PTR_forceAddEventListener_00baed20, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b6920(0x2b6920UL, (void *)static_cast<void (*)(EventDispatcher *, EventListener *)>(&thunk_0x3b6920));
