#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// DrawSync @ 0x4ec6e8

/* xpLibgpu_DrawSync(int) */

int xpLibgpu_DrawSync(int param_1)

{
  return *(int *)((*(unsigned char **)&PTR_g_DispMan_00bc2b20) + 0x18) + *(int *)((*(unsigned char **)&PTR_g_DispMan_00bc2b20) + 8);
}


static lift_fn_register lift_reg_xpLibgpu_DrawSync(0x3ec6e8UL, (void *)static_cast<int (*)(int)>(&xpLibgpu_DrawSync));
