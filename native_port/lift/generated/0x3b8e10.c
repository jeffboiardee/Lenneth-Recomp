#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeHashElement @ 0x3b8e10

void __thiscall thunk_0x3b8e10(Scheduler *self,_hashSelectorEntry *param_1)

{
  lift_icall((void *)&PTR_removeHashElement_00baff98, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b8e10(0x2b8e10UL, (void *)static_cast<void (*)(Scheduler *, _hashSelectorEntry *)>(&thunk_0x3b8e10));
