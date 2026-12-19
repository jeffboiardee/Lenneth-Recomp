#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isScroll @ 0x4b4f10

/* ScrollModule_isScroll() */

unsigned long __thiscall ScrollModule_isScroll(ScrollModule *self)

{
  return ((unsigned char *)self)[0xff];
}


static lift_fn_register lift_reg_ScrollModule_isScroll(0x3b4f10UL, (void *)static_cast<unsigned long (*)(ScrollModule *)>(&ScrollModule_isScroll));
