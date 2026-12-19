#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// appendIn @ 0x3c2900

void __thiscall
thunk_0x3c2900(Scheduler *self,_listEntry **param_1,function *param_2,void *param_3,bool param_4)

{
  lift_icall((void *)&PTR_appendIn_00bb4d10, self, param_1, param_2, param_3, param_4);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c2900(0x2c2900UL, (void *)static_cast<void (*)(Scheduler *, _listEntry **, function *, void *, bool)>(&thunk_0x3c2900));
