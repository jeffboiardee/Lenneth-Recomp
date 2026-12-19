#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// inflateMemoryWithHint @ 0x3c69c0

void thunk_0x3c69c0(uchar *param_1,long param_2,uchar **param_3,long *param_4,long param_5)

{
  lift_icall((void *)&PTR_inflateMemoryWithHint_00bb6d70, param_1, param_2, param_3, param_4, param_5);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c69c0(0x2c69c0UL, (void *)static_cast<void (*)(uchar *, long, uchar **, long *, long)>(&thunk_0x3c69c0));
