#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00871220 @ 0x871220

void FUN_00871220(void) LIFT_C_LABEL("FUN_00871220");
void FUN_00871220(void)

{
  return;
}


static lift_fn_register lift_reg_FUN_00871220(0x771220UL, (void *)static_cast<void (*)()>(&FUN_00871220));
