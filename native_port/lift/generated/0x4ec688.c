#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// PutDispDrawEnvDrawOTag @ 0x4ec688

/* xpLibgpu_PutDispDrawEnvDrawOTag(DISPENV*, DRAWENV*, unsigned long*) */

void xpLibgpu_PutDispDrawEnvDrawOTag(DISPENV *param_1,DRAWENV *param_2,ulong *param_3)

{
  if (DAT_00c260e0 == '\0' && LIFT_DATA_PTR_BYTE(0xac5838) == '\0') {
    DAT_00c26118 = 0;
    DAT_00c26110 = (decltype(lift_load_arg(&DAT_00c26110)))lift_load(&DAT_00c26108, 0, 8);
    return;
  }
  xpLibgpu_PutDispDrawEnv(param_1,param_2);
  xpLibgpu_DrawOTag(param_3);
  return;
}


static lift_fn_register lift_reg_xpLibgpu_PutDispDrawEnvDrawOTag(0x3ec688UL, (void *)static_cast<void (*)(DISPENV *, DRAWENV *, ulong *)>(&xpLibgpu_PutDispDrawEnvDrawOTag));
