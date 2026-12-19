#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setVisibleWithClipMode @ 0x4bbdf0

/* CommonDialogButtons_setVisibleWithClipMode(bool) */

bool CommonDialogButtons_setVisibleWithClipMode(bool param_1)

{
  return param_1;
}


static lift_fn_register lift_reg_CommonDialogButtons_setVisibleWithClipMode(0x3bbdf0UL, (void *)static_cast<bool (*)(bool)>(&CommonDialogButtons_setVisibleWithClipMode));
