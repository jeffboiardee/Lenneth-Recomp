#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsFullClose @ 0x4b9668

/* CommonDialogWindowBase_IsFullClose() const */

unsigned long __thiscall CommonDialogWindowBase_IsFullClose(CommonDialogWindowBase *self)

{
  return ((unsigned char *)self)[0x49];
}


static lift_fn_register lift_reg_CommonDialogWindowBase_IsFullClose(0x3b9668UL, (void *)static_cast<unsigned long (*)(CommonDialogWindowBase *)>(&CommonDialogWindowBase_IsFullClose));
