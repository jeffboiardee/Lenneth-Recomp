#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getScrollModule @ 0x4b9600

/* CommonDialogWindowBase_getScrollModule() */

undefined8 __thiscall CommonDialogWindowBase_getScrollModule(CommonDialogWindowBase *self)

{
  return *(undefined8 *)(*(long *)(((unsigned char *)self) + 8) + 0x18);
}


static lift_fn_register lift_reg_CommonDialogWindowBase_getScrollModule(0x3b9600UL, (void *)static_cast<undefined8 (*)(CommonDialogWindowBase *)>(&CommonDialogWindowBase_getScrollModule));
