#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3c53c0 @ 0x3c53c0

void thunk_0x3c53c0(void)

{
  lift_icall((void *)&PTR_etc1_pkm_is_valid_00bb6270);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c53c0(0x2c53c0UL, (void *)static_cast<void (*)()>(&thunk_0x3c53c0));
