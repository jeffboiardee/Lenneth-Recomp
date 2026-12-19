#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Draw @ 0x42fd3c

/* CMenuMakerLogo_Draw() */

extern "C" void CMenuMakerLogo_Draw(void)

{
  return;
}


static lift_fn_register lift_reg_CMenuMakerLogo_Draw(0x32fd3cUL, (void *)static_cast<void (*)()>(&CMenuMakerLogo_Draw));
