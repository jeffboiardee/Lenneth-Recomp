#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x41907c

/* bootpspScene_init() */

void bootpspScene_init(void)

{
  return;
}


static lift_fn_register lift_reg_bootpspScene_init(0x31907cUL, (void *)static_cast<void (*)()>(&bootpspScene_init));
