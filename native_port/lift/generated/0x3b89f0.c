#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// push_back @ 0x3b89f0

void __thiscall
thunk_0x3b89f0(EventListenerVector *self,EventListener *param_1)

{
  lift_icall((void *)&PTR_push_back_00bafd88, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b89f0(0x2b89f0UL, (void *)static_cast<void (*)(EventListenerVector *, EventListener *)>(&thunk_0x3b89f0));
