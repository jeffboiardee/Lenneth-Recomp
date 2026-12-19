#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00880534 @ 0x880534

void FUN_00880534(void) LIFT_C_LABEL("FUN_00880534");
void FUN_00880534(void)

{
  return;
}


static lift_fn_register lift_reg_FUN_00880534(0x780534UL, (void *)static_cast<void (*)()>(&FUN_00880534));
