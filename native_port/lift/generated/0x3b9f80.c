#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// tgaLoadBuffer @ 0x3b9f80

void thunk_0x3b9f80(uchar *param_1,long param_2)

{
  lift_icall((void *)&PTR_tgaLoadBuffer_00bb0850, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b9f80(0x2b9f80UL, (void *)static_cast<void (*)(uchar *, long)>(&thunk_0x3b9f80));
