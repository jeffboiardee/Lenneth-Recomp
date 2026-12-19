#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unscheduleAllForTarget @ 0x3c85b0

void __thiscall thunk_0x3c85b0(Scheduler *self,void *param_1)

{
  lift_icall((void *)&PTR_unscheduleAllForTarget_00bb7b68, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c85b0(0x2c85b0UL, (void *)static_cast<void (*)(Scheduler *, void *)>(&thunk_0x3c85b0));
