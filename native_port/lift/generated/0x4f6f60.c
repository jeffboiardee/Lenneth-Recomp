#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setColorType @ 0x4f6f60

/* XpFont_setColorType(unsigned int) */

void __thiscall XpFont_setColorType(XpFont *self,uint param_1)

{
  *(uint *)(((unsigned char *)self) + 0x1c) = param_1;
  *(undefined ***)(((unsigned char *)self) + 0x38) = &PTR_DAT_00bf6090 + (ulong)param_1 * 2;
  return;
}


static lift_fn_register lift_reg_XpFont_setColorType(0x3f6f60UL, (void *)static_cast<void (*)(XpFont *, uint)>(&XpFont_setColorType));
