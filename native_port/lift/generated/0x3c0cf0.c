#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithJpgData @ 0x3c0cf0

void thunk_0x3c0cf0(uchar *param_1,long param_2)

{
  lift_icall((void *)&PTR_initWithJpgData_00bb3f08, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c0cf0(0x2c0cf0UL, (void *)static_cast<void (*)(uchar *, long)>(&thunk_0x3c0cf0));
