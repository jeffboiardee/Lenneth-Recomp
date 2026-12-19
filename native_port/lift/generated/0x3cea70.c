#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x3cea70

void __thiscall thunk_0x3cea70(Scheduler *self,float param_1)

{
  lift_icall((void *)&PTR_update_00bbadc8, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cea70(0x2cea70UL, (void *)static_cast<void (*)(Scheduler *, float)>(&thunk_0x3cea70));
