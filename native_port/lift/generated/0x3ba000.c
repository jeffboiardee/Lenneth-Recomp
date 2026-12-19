#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// sortEventListeners @ 0x3ba000

void __thiscall
thunk_0x3ba000(EventDispatcher *self,void *param_1)

{
  lift_icall((void *)&PTR_sortEventListeners_00bb0890, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ba000(0x2ba000UL, (void *)static_cast<void (*)(EventDispatcher *, void *)>(&thunk_0x3ba000));
