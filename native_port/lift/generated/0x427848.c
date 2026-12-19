#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsButtonRight @ 0x427848

/* CMenuManager_IsButtonRight() */

extern "C" void CMenuManager_IsButtonRight(void)

{
  CJoyPad_IsRepeat(1);
  return;
}


static lift_fn_register lift_reg_CMenuManager_IsButtonRight(0x327848UL, (void *)static_cast<void (*)()>(&CMenuManager_IsButtonRight));
