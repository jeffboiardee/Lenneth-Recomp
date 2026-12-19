#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x3b7330

void __thiscall thunk_0x3b7330(Timer *self,float param_1)

{
  lift_icall((void *)&PTR_update_00baf228, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b7330(0x2b7330UL, (void *)static_cast<void (*)(Timer *, float)>(&thunk_0x3b7330));
