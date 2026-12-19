#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// TPageClutCacheClear @ 0x4ed9a0

/* xpLibgpu_TPageClutCacheClear(PS1_RECT const*) */

void xpLibgpu_TPageClutCacheClear(PS1_RECT *param_1)

{
                    /* WARNING: Could not recover jumptable at 0x004ed9bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(**(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) + 0x70), *(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8),param_1);
  return;
}


static lift_fn_register lift_reg_xpLibgpu_TPageClutCacheClear(0x3ed9a0UL, (void *)static_cast<void (*)(PS1_RECT *)>(&xpLibgpu_TPageClutCacheClear));
