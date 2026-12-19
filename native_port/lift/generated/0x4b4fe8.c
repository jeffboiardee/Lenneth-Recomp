#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isScrollBarMode @ 0x4b4fe8

/* ScrollModule_isScrollBarMode() */

bool __thiscall ScrollModule_isScrollBarMode(ScrollModule *self)

{
  return *(long *)(((unsigned char *)self) + 0x20) != 0;
}


static lift_fn_register lift_reg_ScrollModule_isScrollBarMode(0x3b4fe8UL, (void *)static_cast<bool (*)(ScrollModule *)>(&ScrollModule_isScrollBarMode));
