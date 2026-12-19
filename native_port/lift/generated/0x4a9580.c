#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// LiteDraw @ 0x4a9580

/* LiteDraw_LiteDraw() */

void __thiscall LiteDraw_LiteDraw(LiteDraw *self)

{
  *(undefined8 *)self = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 10;
  return;
}


static lift_fn_register lift_reg_LiteDraw_LiteDraw(0x3a9580UL, (void *)static_cast<void (*)(LiteDraw *)>(&LiteDraw_LiteDraw));
