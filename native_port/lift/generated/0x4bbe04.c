#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setVisible @ 0x4bbe04

/* CommonDialogButtons_setVisible(bool) */

bool CommonDialogButtons_setVisible(bool param_1)

{
  return param_1;
}


static lift_fn_register lift_reg_CommonDialogButtons_setVisible(0x3bbe04UL, (void *)static_cast<bool (*)(bool)>(&CommonDialogButtons_setVisible));
