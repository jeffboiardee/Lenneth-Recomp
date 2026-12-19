#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x416660

/* AppMain_update() */

void AppMain_update(void)

{
  return;
}


static lift_fn_register lift_reg_AppMain_update(0x316660UL, (void *)static_cast<void (*)()>(&AppMain_update));
