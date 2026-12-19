#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_zfree @ 0x3d6480

void thunk_0x3d6480(void) LIFT_C_LABEL("png_zfree");
void thunk_0x3d6480(void)

{
  lift_icall((void *)&PTR_png_zfree_00bbead0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d6480(0x2d6480UL, (void *)static_cast<void (*)()>(&thunk_0x3d6480));
