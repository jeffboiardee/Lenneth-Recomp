#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3bef20 @ 0x3bef20

void thunk_0x3bef20(void)

{
  lift_icall((void *)&PTR_FT_Done_GlyphSlot_00bb3020);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bef20(0x2bef20UL, (void *)static_cast<void (*)()>(&thunk_0x3bef20));
