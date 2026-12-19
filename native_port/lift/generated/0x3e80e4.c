#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// debugLogOut @ 0x3e80e4

/* CSprSSBP_debugLogOut() */

void CSprSSBP_debugLogOut(void)

{
  return;
}


static lift_fn_register lift_reg_CSprSSBP_debugLogOut(0x2e80e4UL, (void *)static_cast<void (*)()>(&CSprSSBP_debugLogOut));
