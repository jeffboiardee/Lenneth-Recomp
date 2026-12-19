#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// convertRGB888ToFormat @ 0x3cc910

void thunk_0x3cc910(void)

{
  lift_icall((void *)&PTR_convertRGB888ToFormat_00bb9d18);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cc910(0x2cc910UL, (void *)static_cast<void (*)()>(&thunk_0x3cc910));
