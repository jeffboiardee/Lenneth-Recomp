#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// convertRGBA8888ToFormat @ 0x3c0040

void thunk_0x3c0040(void)

{
  lift_icall((void *)&PTR_convertRGBA8888ToFormat_00bb38b0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c0040(0x2c0040UL, (void *)static_cast<void (*)()>(&thunk_0x3c0040));
