#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// inflateMemory @ 0x3c0570

void thunk_0x3c0570(uchar *param_1,long param_2,uchar **param_3)

{
  lift_icall((void *)&PTR_inflateMemory_00bb3b48, param_1, param_2, param_3);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c0570(0x2c0570UL, (void *)static_cast<void (*)(uchar *, long, uchar **)>(&thunk_0x3c0570));
