#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setShadow @ 0x4f6ff4

/* XpFont_setShadow(float) */

void __thiscall XpFont_setShadow(XpFont *self,float param_1)

{
  *(float *)(((unsigned char *)self) + 0x14) = param_1;
  return;
}


static lift_fn_register lift_reg_XpFont_setShadow(0x3f6ff4UL, (void *)static_cast<void (*)(XpFont *, float)>(&XpFont_setShadow));
