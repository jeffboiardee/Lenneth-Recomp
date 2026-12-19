#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getScissorNode @ 0x4ca4e8

/* CommonDialog_getScissorNode() */

undefined8 __thiscall CommonDialog_getScissorNode(CommonDialog *self)

{
  return *(undefined8 *)(*(long *)(((unsigned char *)self) + 8) + 0x10);
}


static lift_fn_register lift_reg_CommonDialog_getScissorNode(0x3ca4e8UL, (void *)static_cast<undefined8 (*)(CommonDialog *)>(&CommonDialog_getScissorNode));
