#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unscheduleUpdate @ 0x3c6190

void __thiscall thunk_0x3c6190(Scheduler *self,void *param_1)

{
  lift_icall((void *)&PTR_unscheduleUpdate_00bb6958, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c6190(0x2c6190UL, (void *)static_cast<void (*)(Scheduler *, void *)>(&thunk_0x3c6190));
