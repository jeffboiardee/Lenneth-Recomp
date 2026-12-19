#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CheckFlg @ 0x4ed304

/* xpLibgpu_CheckFlg(int) */

uint xpLibgpu_CheckFlg(int param_1)

{
  return *(uint *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 4) & param_1;
}


static lift_fn_register lift_reg_xpLibgpu_CheckFlg(0x3ed304UL, (void *)static_cast<uint (*)(int)>(&xpLibgpu_CheckFlg));
