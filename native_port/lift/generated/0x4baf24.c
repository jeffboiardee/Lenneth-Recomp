#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CommonDialogTextDisp @ 0x4baf24

/* CommonDialogTextDisp_dtor() */

void __thiscall CommonDialogTextDisp_dtor__0x4baf24(CommonDialogTextDisp *self)

{
  CommonDialogTextDisp_dtor(self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_CommonDialogTextDisp_dtor(0x3baf24UL, (void *)static_cast<void (*)(CommonDialogTextDisp *)>(&CommonDialogTextDisp_dtor__0x4baf24));
