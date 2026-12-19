#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// schedulePerFrame @ 0x3d3820

void __thiscall
thunk_0x3d3820(Scheduler *self,function *param_1,void *param_2,int param_3,bool param_4)

{
  lift_icall((void *)&PTR_schedulePerFrame_00bbd4a0, self, param_1, param_2, param_3, param_4);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d3820(0x2d3820UL, (void *)static_cast<void (*)(Scheduler *, function *, void *, int, bool)>(&thunk_0x3d3820));
