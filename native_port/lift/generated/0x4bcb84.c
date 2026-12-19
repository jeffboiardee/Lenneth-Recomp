#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getLastTouchButtonId @ 0x4bcb84

/* CommonDialog_getLastTouchButtonId() const */

undefined4 __thiscall CommonDialog_getLastTouchButtonId(CommonDialog *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x248);
}


static lift_fn_register lift_reg_CommonDialog_getLastTouchButtonId(0x3bcb84UL, (void *)static_cast<undefined4 (*)(CommonDialog *)>(&CommonDialog_getLastTouchButtonId));
