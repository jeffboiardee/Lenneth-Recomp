#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isLock @ 0x4b4f18

/* ScrollModule_isLock() */

unsigned long __thiscall ScrollModule_isLock(ScrollModule *self)

{
  return ((unsigned char *)self)[0xfe];
}


static lift_fn_register lift_reg_ScrollModule_isLock(0x3b4f18UL, (void *)static_cast<unsigned long (*)(ScrollModule *)>(&ScrollModule_isLock));
