#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithPVRv2Data @ 0x3b8cc0

void __thiscall thunk_0x3b8cc0(Image *self,uchar *param_1,long param_2)

{
  lift_icall((void *)&PTR_initWithPVRv2Data_00bafef0, self, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b8cc0(0x2b8cc0UL, (void *)static_cast<void (*)(Image *, uchar *, long)>(&thunk_0x3b8cc0));
