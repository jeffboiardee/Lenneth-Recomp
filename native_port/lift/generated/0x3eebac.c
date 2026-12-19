#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsCancel @ 0x3eebac

/* CJoyPad_IsCancel() */

bool CJoyPad_IsCancel(void)

{
  return *(int *)(*(long *)(*(unsigned char **)&PTR_s_pInstance_00bbfe18) + 0x18) == 1;
}


static lift_fn_register lift_reg_CJoyPad_IsCancel(0x2eebacUL, (void *)static_cast<bool (*)()>(&CJoyPad_IsCancel));
