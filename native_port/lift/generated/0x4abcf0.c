#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setExAddSpace @ 0x4abcf0

/* FLabel_setExAddSpace(int) */

void __thiscall FLabel_setExAddSpace(FLabel *self,int param_1)

{
  ((unsigned char *)self)[0x84] = SUB41(param_1,0);
  return;
}


static lift_fn_register lift_reg_FLabel_setExAddSpace(0x3abcf0UL, (void *)static_cast<void (*)(FLabel *, int)>(&FLabel_setExAddSpace));
