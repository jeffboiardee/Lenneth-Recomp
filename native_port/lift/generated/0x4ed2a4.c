#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// EnableFlg @ 0x4ed2a4

/* xpLibgpu_EnableFlg(int) */

void xpLibgpu_EnableFlg(int param_1)

{
  *(uint *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 4) = *(uint *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 4) | param_1;
  return;
}


static lift_fn_register lift_reg_xpLibgpu_EnableFlg(0x3ed2a4UL, (void *)static_cast<void (*)(int)>(&xpLibgpu_EnableFlg));
