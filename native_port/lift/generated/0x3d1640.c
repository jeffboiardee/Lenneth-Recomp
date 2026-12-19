#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3d1640 @ 0x3d1640

void thunk_0x3d1640(void)

{
  lift_icall((void *)&PTR_FT_Done_FreeType_00bbc3b0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d1640(0x2d1640UL, (void *)static_cast<void (*)()>(&thunk_0x3d1640));
