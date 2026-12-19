#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setScrollModule @ 0x4b95ec

/* CommonDialogWindowBase_setScrollModule(ScrollModule*) */

void __thiscall
CommonDialogWindowBase_setScrollModule(CommonDialogWindowBase *self,ScrollModule *param_1)

{
  *(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18) = param_1;
  *(undefined1 *)(*(long *)(((unsigned char *)self) + 8) + 0x20) = 0;
  return;
}


static lift_fn_register lift_reg_CommonDialogWindowBase_setScrollModule(0x3b95ecUL, (void *)static_cast<void (*)(CommonDialogWindowBase *, ScrollModule *)>(&CommonDialogWindowBase_setScrollModule));
