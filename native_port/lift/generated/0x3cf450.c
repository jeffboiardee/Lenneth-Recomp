#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeEventListenersForListenerID @ 0x3cf450

void __thiscall
thunk_0x3cf450(EventDispatcher *self,void *param_1)

{
  lift_icall((void *)&PTR_removeEventListenersForListenerID_00bbb2b8, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cf450(0x2cf450UL, (void *)static_cast<void (*)(EventDispatcher *, void *)>(&thunk_0x3cf450));
