#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeAllEventListeners @ 0x3cb4d0

void __thiscall thunk_0x3cb4d0(EventDispatcher *self)

{
  lift_icall((void *)&PTR_removeAllEventListeners_00bb92f8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cb4d0(0x2cb4d0UL, (void *)static_cast<void (*)(EventDispatcher *)>(&thunk_0x3cb4d0));
