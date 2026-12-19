#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x4bb5ec

/* CommonDialogTextDisp_update(CommonDialogWindowBase::WINDOW_STATE) */

undefined8 __thiscall CommonDialogTextDisp_update(CommonDialogTextDisp *self,int param_2)

{
  if (param_2 == 5) {
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x40), self,0);
  }
  return 0;
}


static lift_fn_register lift_reg_CommonDialogTextDisp_update(0x3bb5ecUL, (void *)static_cast<undefined8 (*)(CommonDialogTextDisp *, int)>(&CommonDialogTextDisp_update));
