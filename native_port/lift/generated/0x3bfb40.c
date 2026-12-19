#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3bfb40 @ 0x3bfb40

void thunk_0x3bfb40(void)

{
  lift_icall((void *)&PTR_FT_GlyphLoader_Reset_00bb3630);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bfb40(0x2bfb40UL, (void *)static_cast<void (*)()>(&thunk_0x3bfb40));
