#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getNowScrollVal @ 0x4b4c18

/* ScrollModule_getNowScrollVal() */

undefined4 __thiscall ScrollModule_getNowScrollVal(ScrollModule *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0xdc);
}


static lift_fn_register lift_reg_ScrollModule_getNowScrollVal(0x3b4c18UL, (void *)static_cast<undefined4 (*)(ScrollModule *)>(&ScrollModule_getNowScrollVal));
