#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// dispatchTouchEventToListeners @ 0x3c4f80

void __thiscall
thunk_0x3c4f80(EventDispatcher *self,EventListenerVector *param_1,function *param_2)

{
  lift_icall((void *)&PTR_dispatchTouchEventToListeners_00bb6050, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c4f80(0x2c4f80UL, (void *)static_cast<void (*)(EventDispatcher *, EventListenerVector *, function *)>(&thunk_0x3c4f80));
