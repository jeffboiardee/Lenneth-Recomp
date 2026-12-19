#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// inflateCCZBuffer @ 0x3b62d0

void thunk_0x3b62d0(uchar *param_1,long param_2,uchar **param_3)

{
  lift_icall((void *)&PTR_inflateCCZBuffer_00bae9f8, param_1, param_2, param_3);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b62d0(0x2b62d0UL, (void *)static_cast<void (*)(uchar *, long, uchar **)>(&thunk_0x3b62d0));
