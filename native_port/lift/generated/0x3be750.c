#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isCCZBuffer @ 0x3be750

void thunk_0x3be750(uchar *param_1,long param_2)

{
  lift_icall((void *)&PTR_isCCZBuffer_00bb2c38, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3be750(0x2be750UL, (void *)static_cast<void (*)(uchar *, long)>(&thunk_0x3be750));
