#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setAlphaAdr @ 0x4f6fd0

/* XpFont_setAlphaAdr(unsigned int, int) */

void __thiscall XpFont_setAlphaAdr(XpFont *self,uint param_1,int param_2)

{
  *(uint *)(((unsigned char *)self) + 0x10) = param_1;
  if (param_2 < 0) {
    *(undefined8 *)(((unsigned char *)self) + 8) = 0;
    return;
  }
  *(undefined4 *)(((unsigned char *)self) + 8) = 2;
  *(uint *)(((unsigned char *)self) + 0xc) = param_2 & 3;
  return;
}


static lift_fn_register lift_reg_XpFont_setAlphaAdr(0x3f6fd0UL, (void *)static_cast<void (*)(XpFont *, uint, int)>(&XpFont_setAlphaAdr));
