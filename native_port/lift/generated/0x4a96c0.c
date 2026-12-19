#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// end @ 0x4a96c0

/* LiteDraw_end() */

void __thiscall LiteDraw_end(LiteDraw *self)

{
  return;
}

static lift_fn_register lift_reg_LiteDraw_end_3a96c0(0x3a96c0UL, (void *)static_cast<void (*)(LiteDraw *)>(&LiteDraw_end));
