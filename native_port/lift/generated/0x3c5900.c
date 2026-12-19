#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unscheduleAllWithMinPriority @ 0x3c5900

void __thiscall thunk_0x3c5900(Scheduler *self,int param_1)

{
  lift_icall((void *)&PTR_unscheduleAllWithMinPriority_00bb6510, self,param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c5900(0x2c5900UL, (void *)static_cast<void (*)(Scheduler *, int)>(&thunk_0x3c5900));
