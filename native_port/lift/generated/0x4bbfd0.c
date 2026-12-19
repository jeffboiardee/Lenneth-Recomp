#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getLastTouchButtonId @ 0x4bbfd0

/* CommonDialogButtons_getLastTouchButtonId() const */

undefined4 __thiscall CommonDialogButtons_getLastTouchButtonId(CommonDialogButtons *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0xa8);
}


static lift_fn_register lift_reg_CommonDialogButtons_getLastTouchButtonId(0x3bbfd0UL, (void *)static_cast<undefined4 (*)(CommonDialogButtons *)>(&CommonDialogButtons_getLastTouchButtonId));
