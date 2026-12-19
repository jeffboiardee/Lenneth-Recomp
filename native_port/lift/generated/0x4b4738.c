#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// resetScrollAutoMoveVal @ 0x4b4738

/* ScrollModule_resetScrollAutoMoveVal() */

void __thiscall ScrollModule_resetScrollAutoMoveVal(ScrollModule *self)

{
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  return;
}


static lift_fn_register lift_reg_ScrollModule_resetScrollAutoMoveVal(0x3b4738UL, (void *)static_cast<void (*)(ScrollModule *)>(&ScrollModule_resetScrollAutoMoveVal));
