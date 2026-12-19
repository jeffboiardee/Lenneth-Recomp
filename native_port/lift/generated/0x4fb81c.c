#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setCurrentPtrTop @ 0x4fb81c

/* MessageAccess_setCurrentPtrTop(unsigned char const*) */

void __thiscall MessageAccess_setCurrentPtrTop(MessageAccess *self,uchar *param_1)

{
  *(uchar **)self = param_1;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  return;
}


static lift_fn_register lift_reg_MessageAccess_setCurrentPtrTop(0x3fb81cUL, (void *)static_cast<void (*)(MessageAccess *, uchar *)>(&MessageAccess_setCurrentPtrTop));
