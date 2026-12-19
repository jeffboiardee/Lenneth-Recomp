#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setLock @ 0x4b4f20

/* ScrollModule_setLock(bool) */

void __thiscall ScrollModule_setLock(ScrollModule *self,bool param_1)

{
  ((unsigned char *)self)[0xfe] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_ScrollModule_setLock(0x3b4f20UL, (void *)static_cast<void (*)(ScrollModule *, bool)>(&ScrollModule_setLock));
