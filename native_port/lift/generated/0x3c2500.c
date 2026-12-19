#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3c2500 @ 0x3c2500

void thunk_0x3c2500(void)

{
  lift_icall((void *)&PTR_etc1_pkm_get_height_00bb4b10);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c2500(0x2c2500UL, (void *)static_cast<void (*)()>(&thunk_0x3c2500));
