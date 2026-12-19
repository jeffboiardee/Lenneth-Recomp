#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithATITCData @ 0x3c1340

void __thiscall thunk_0x3c1340(Image *self,uchar *param_1,long param_2)

{
  lift_icall((void *)&PTR_initWithATITCData_00bb4230, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c1340(0x2c1340UL, (void *)static_cast<void (*)(Image *, uchar *, long)>(&thunk_0x3c1340));
