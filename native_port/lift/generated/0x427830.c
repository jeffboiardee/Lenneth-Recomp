#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsButtonUp @ 0x427830

/* CMenuManager_IsButtonUp() */

extern "C" void CMenuManager_IsButtonUp(void)

{
  CJoyPad_IsRepeat(0);
  return;
}


static lift_fn_register lift_reg_CMenuManager_IsButtonUp(0x327830UL, (void *)static_cast<void (*)()>(&CMenuManager_IsButtonUp));
