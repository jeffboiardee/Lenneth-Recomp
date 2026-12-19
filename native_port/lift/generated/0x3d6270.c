#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3d6270 @ 0x3d6270

void thunk_0x3d6270(void)

{
  lift_icall((void *)&PTR_FT_Done_Face_00bbe9c8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d6270(0x2d6270UL, (void *)static_cast<void (*)()>(&thunk_0x3d6270));
