#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// dissociateNodeAndEventListener @ 0x3b8270

void __thiscall
thunk_0x3b8270(EventDispatcher *self,Node *param_1,EventListener *param_2)

{
  lift_icall((void *)&PTR_dissociateNodeAndEventListener_00baf9c8, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b8270(0x2b8270UL, (void *)static_cast<void (*)(EventDispatcher *, Node *, EventListener *)>(&thunk_0x3b8270));
