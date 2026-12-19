#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// resetScrollVal @ 0x4b472c

/* ScrollModule_resetScrollVal() */

void __thiscall ScrollModule_resetScrollVal(ScrollModule *self)

{
  *(undefined4 *)(((unsigned char *)self) + 0xdc) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xe0) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xfc) = 0x0;
  return;
}


static lift_fn_register lift_reg_ScrollModule_resetScrollVal(0x3b472cUL, (void *)static_cast<void (*)(ScrollModule *)>(&ScrollModule_resetScrollVal));
