#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getPixelFormatInfoMap @ 0x3ce910

void thunk_0x3ce910(void)

{
  lift_icall((void *)&PTR_getPixelFormatInfoMap_00bbad18);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ce910(0x2ce910UL, (void *)static_cast<void (*)()>(&thunk_0x3ce910));
