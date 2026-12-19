#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDrawType @ 0x4abcf8

/* FLabel_setDrawType(FLabel::S_FONT_DRAW_TYPE) */

void __thiscall FLabel_setDrawType(FLabel *self,undefined8 param_2)

{
  FLabel_setDrawTypeFunc(self,param_2,0);
  return;
}


static lift_fn_register lift_reg_FLabel_setDrawType(0x3abcf8UL, (void *)static_cast<void (*)(FLabel *, undefined8)>(&FLabel_setDrawType));
