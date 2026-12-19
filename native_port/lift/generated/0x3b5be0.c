#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// priorityIn @ 0x3b5be0

void __thiscall
thunk_0x3b5be0(Scheduler *self,_listEntry **param_1,function *param_2,void *param_3,int param_4,
          bool param_5)

{
  lift_icall((void *)&PTR_priorityIn_00bae680);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b5be0(0x2b5be0UL, (void *)static_cast<void (*)(Scheduler *, _listEntry **, function *, void *, int, bool)>(&thunk_0x3b5be0));
