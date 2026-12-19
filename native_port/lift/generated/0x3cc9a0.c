#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3cc9a0 @ 0x3cc9a0

void thunk_0x3cc9a0(void)

{
  lift_icall((void *)&PTR_FT_GlyphLoader_Done_00bb9d60);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cc9a0(0x2cc9a0UL, (void *)static_cast<void (*)()>(&thunk_0x3cc9a0));
