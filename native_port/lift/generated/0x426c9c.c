#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Draw @ 0x426c9c

/* CMenuBase_Draw() */

extern "C" void CMenuBase_Draw(void)

{
  return;
}


static lift_fn_register lift_reg_CMenuBase_Draw(0x326c9cUL, (void *)static_cast<void (*)()>(&CMenuBase_Draw));
