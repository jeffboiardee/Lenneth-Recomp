#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3cc980 @ 0x3cc980

void thunk_0x3cc980(void)

{
  lift_icall((void *)&PTR_FT_GlyphLoader_Rewind_00bb9d50);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cc980(0x2cc980UL, (void *)static_cast<void (*)()>(&thunk_0x3cc980));
