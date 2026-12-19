#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// tgaLoadHeader @ 0x3c21a0

void thunk_0x3c21a0(uchar *param_1,ulong param_2,sImageTGA *param_3)

{
  lift_icall((void *)&PTR_tgaLoadHeader_00bb4960, param_1, param_2, param_3);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c21a0(0x2c21a0UL, (void *)static_cast<void (*)(uchar *, ulong, sImageTGA *)>(&thunk_0x3c21a0));
