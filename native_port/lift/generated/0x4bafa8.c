#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setCustomFlag @ 0x4bafa8

/* CommonDialogTextDisp_setCustomFlag(bool) */

void __thiscall CommonDialogTextDisp_setCustomFlag(CommonDialogTextDisp *self,bool param_1)

{
  ((unsigned char *)self)[0x4c] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_CommonDialogTextDisp_setCustomFlag(0x3bafa8UL, (void *)static_cast<void (*)(CommonDialogTextDisp *, bool)>(&CommonDialogTextDisp_setCustomFlag));
