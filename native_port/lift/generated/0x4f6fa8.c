#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setColorNo @ 0x4f6fa8

/* XpFont_setColorNo(unsigned int) */

void __thiscall XpFont_setColorNo(XpFont *self,uint param_1)

{
  if (*(uint *)(*(long **)(((unsigned char *)self) + 0x38) + 1) <= param_1) {
    param_1 = 0;
  }
  *(uint *)(((unsigned char *)self) + 0x18) = param_1;
  *(uint *)(((unsigned char *)self) + 4) = *(uint *)(**(long **)(((unsigned char *)self) + 0x38) + (ulong)param_1 * 4) & 0xffffff;
  return;
}


static lift_fn_register lift_reg_XpFont_setColorNo(0x3f6fa8UL, (void *)static_cast<void (*)(XpFont *, uint)>(&XpFont_setColorNo));
