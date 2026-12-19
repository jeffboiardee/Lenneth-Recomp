#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// registPos @ 0x4b4c20

/* ScrollModule_registPos() */

void __thiscall ScrollModule_registPos(ScrollModule *self)

{
  *(undefined4 *)(((unsigned char *)self) + 0xf0) = *(undefined4 *)(((unsigned char *)self) + 0xdc);
  return;
}


static lift_fn_register lift_reg_ScrollModule_registPos(0x3b4c20UL, (void *)static_cast<void (*)(ScrollModule *)>(&ScrollModule_registPos));
