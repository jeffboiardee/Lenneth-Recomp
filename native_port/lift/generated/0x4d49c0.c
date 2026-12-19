#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setLockPadMode @ 0x4d49c0

/* VirtualPad_setLockPadMode(bool) */

void __thiscall VirtualPad_setLockPadMode(VirtualPad *self,bool param_1)

{
  ((unsigned char *)self)[0xf0] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_VirtualPad_setLockPadMode(0x3d49c0UL, (void *)static_cast<void (*)(VirtualPad *, bool)>(&VirtualPad_setLockPadMode));
