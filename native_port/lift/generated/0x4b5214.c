#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// autoControllerScrollUpdate @ 0x4b5214

/* ScrollModule_autoControllerScrollUpdate() */

undefined8 __thiscall ScrollModule_autoControllerScrollUpdate(ScrollModule *self)

{
  if (((unsigned char *)self)[0xfc] == (unsigned char)0x0) {
    return 0;
  }
  ScrollModule_moveFunc(self,0.0);
  return 1;
}


static lift_fn_register lift_reg_ScrollModule_autoControllerScrollUpdate(0x3b5214UL, (void *)static_cast<undefined8 (*)(ScrollModule *)>(&ScrollModule_autoControllerScrollUpdate));
