#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// dispatchCustomEvent @ 0x3b5f30

void __thiscall
thunk_0x3b5f30(EventDispatcher *self,void *param_1,void *param_2)

{
  lift_icall((void *)&PTR_dispatchCustomEvent_00bae828, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b5f30(0x2b5f30UL, (void *)static_cast<void (*)(EventDispatcher *, void *, void *)>(&thunk_0x3b5f30));
