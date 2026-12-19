#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDefaultAlphaPixelFormat @ 0x3bb430

void thunk_0x3bb430(void)

{
  lift_icall((void *)&PTR_setDefaultAlphaPixelFormat_00bb12a8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bb430(0x2bb430UL, (void *)static_cast<void (*)()>(&thunk_0x3bb430));
