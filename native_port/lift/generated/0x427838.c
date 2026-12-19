#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsButtonDown @ 0x427838

/* CMenuManager_IsButtonDown() */

extern "C" void CMenuManager_IsButtonDown(void)

{
  CJoyPad_IsRepeat(2);
  return;
}


static lift_fn_register lift_reg_CMenuManager_IsButtonDown(0x327838UL, (void *)static_cast<void (*)()>(&CMenuManager_IsButtonDown));
