#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x41665c

/* AppMain_init() */

void AppMain_init(void)

{
  return;
}


static lift_fn_register lift_reg_AppMain_init(0x31665cUL, (void *)static_cast<void (*)()>(&AppMain_init));
