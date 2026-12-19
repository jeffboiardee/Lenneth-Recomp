#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// associateNodeAndEventListener @ 0x3be050

void __thiscall
thunk_0x3be050(EventDispatcher *self,Node *param_1,EventListener *param_2)

{
  lift_icall((void *)&PTR_associateNodeAndEventListener_00bb28b8, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3be050(0x2be050UL, (void *)static_cast<void (*)(EventDispatcher *, Node *, EventListener *)>(&thunk_0x3be050));
