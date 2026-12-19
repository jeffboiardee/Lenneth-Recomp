#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// close @ 0x4bb5e8

/* CommonDialogTextDisp_close(int) */

int CommonDialogTextDisp_close(int param_1)

{
  return param_1;
}


static lift_fn_register lift_reg_CommonDialogTextDisp_close(0x3bb5e8UL, (void *)static_cast<int (*)(int)>(&CommonDialogTextDisp_close));
