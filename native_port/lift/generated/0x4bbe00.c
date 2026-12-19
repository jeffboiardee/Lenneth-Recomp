#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setVisibleWithoutClipMode @ 0x4bbe00

/* CommonDialogButtons_setVisibleWithoutClipMode(bool) */

bool CommonDialogButtons_setVisibleWithoutClipMode(bool param_1)

{
  return param_1;
}


static lift_fn_register lift_reg_CommonDialogButtons_setVisibleWithoutClipMode(0x3bbe00UL, (void *)static_cast<bool (*)(bool)>(&CommonDialogButtons_setVisibleWithoutClipMode));
