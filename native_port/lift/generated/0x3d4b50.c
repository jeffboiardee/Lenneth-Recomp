#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_upsampler @ 0x3d4b50

void thunk_0x3d4b50__0x3d4b50(void);
void thunk_0x3d4b50__0x3d4b50(void)

{
  lift_icall((void *)&PTR_jinit_upsampler_00bbde38);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d4b50(0x2d4b50UL, (void *)static_cast<void (*)()>(&thunk_0x3d4b50__0x3d4b50));
