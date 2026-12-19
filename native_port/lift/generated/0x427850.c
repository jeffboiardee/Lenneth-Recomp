#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsButtonDecision @ 0x427850

/* CMenuManager_IsButtonDecision() */

extern "C" void CMenuManager_IsButtonDecision(void)

{
  lift_icall((void *)&PTR_IsDecision_00bb7c40);
  return;
}


static lift_fn_register lift_reg_CMenuManager_IsButtonDecision(0x327850UL, (void *)static_cast<void (*)()>(&CMenuManager_IsButtonDecision));
