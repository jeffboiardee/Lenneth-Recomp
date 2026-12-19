#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsButtonLeft @ 0x427840

/* CMenuManager_IsButtonLeft() */

extern "C" void CMenuManager_IsButtonLeft(void)

{
  CJoyPad_IsRepeat(3);
  return;
}


static lift_fn_register lift_reg_CMenuManager_IsButtonLeft(0x327840UL, (void *)static_cast<void (*)()>(&CMenuManager_IsButtonLeft));
