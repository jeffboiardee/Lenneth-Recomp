#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// attachRegistPos @ 0x4b4c2c

/* ScrollModule_attachRegistPos() */

void __thiscall ScrollModule_attachRegistPos(ScrollModule *self)

{
  ScrollModule_forceScrollTop(self);
  ScrollModule_moveFunc(self,*(float *)(((unsigned char *)self) + 0xf0));
  return;
}


static lift_fn_register lift_reg_ScrollModule_attachRegistPos(0x3b4c2cUL, (void *)static_cast<void (*)(ScrollModule *)>(&ScrollModule_attachRegistPos));
