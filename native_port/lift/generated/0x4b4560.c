#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getScrollMaxVal @ 0x4b4560

/* ScrollModule_getScrollMaxVal() */

int __thiscall ScrollModule_getScrollMaxVal(ScrollModule *self)

{
  return (int)*(float *)(((unsigned char *)self) + 0xe0);
}


static lift_fn_register lift_reg_ScrollModule_getScrollMaxVal(0x3b4560UL, (void *)static_cast<int (*)(ScrollModule *)>(&ScrollModule_getScrollMaxVal));
