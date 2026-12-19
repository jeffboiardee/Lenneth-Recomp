#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CreateSSAE_and_AutoBind @ 0x3e5e04

/* CSprSSBP_CreateSSAE_and_AutoBind(char const*, int) */

lift_vreg CSprSSBP_CreateSSAE_and_AutoBind(char *param_1,int param_2)

{
  return ZEXT416((uint)param_2) << 0x40;
}


static lift_fn_register lift_reg_CSprSSBP_CreateSSAE_and_AutoBind(0x2e5e04UL, (void *)static_cast<lift_vreg (*)(char *, int)>(&CSprSSBP_CreateSSAE_and_AutoBind));
