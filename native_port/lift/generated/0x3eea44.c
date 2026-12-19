#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsDecision @ 0x3eea44

/* CJoyPad_IsDecision() */

bool CJoyPad_IsDecision(void)

{
  return *(int *)(*(long *)(*(unsigned char **)&PTR_s_pInstance_00bbfe18) + 0x14) == 1;
}


static lift_fn_register lift_reg_CJoyPad_IsDecision(0x2eea44UL, (void *)static_cast<bool (*)()>(&CJoyPad_IsDecision));
