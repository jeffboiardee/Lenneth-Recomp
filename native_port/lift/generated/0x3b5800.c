#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isGZipBuffer @ 0x3b5800

void thunk_0x3b5800(uchar *param_1,long param_2)

{
  lift_icall((void *)&PTR_isGZipBuffer_00bae490, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b5800(0x2b5800UL, (void *)static_cast<void (*)(uchar *, long)>(&thunk_0x3b5800));
