#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// dispatchTouchEvent @ 0x3ce8a0

void __thiscall
thunk_0x3ce8a0(EventDispatcher *self,EventTouch *param_1)

{
  lift_icall((void *)&PTR_dispatchTouchEvent_00bbace0, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ce8a0(0x2ce8a0UL, (void *)static_cast<void (*)(EventDispatcher *, EventTouch *)>(&thunk_0x3ce8a0));
