#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsBackButton @ 0x3ef0cc

/* CJoyPad_IsBackButton() */

undefined8 CJoyPad_IsBackButton(void)

{
  if (*(int *)(*(long *)(*(unsigned char **)&PTR_s_pInstance_00bbfe18) + 0x38) < 1) {
    return 0;
  }
  (*(unsigned char **)lift_load(&PTR_s_instance_00bc0fd0, 0, 8))[0x92] = 1;
  return 1;
}


static lift_fn_register lift_reg_CJoyPad_IsBackButton(0x2ef0ccUL, (void *)static_cast<undefined8 (*)()>(&CJoyPad_IsBackButton));
