#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeTexCache @ 0x4ed958

/* xpLibgpu_removeTexCache(unsigned int, void const*) */

void xpLibgpu_removeTexCache(uint param_1,void *param_2)

{
                    /* WARNING: Could not recover jumptable at 0x004ed978. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(**(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) + 0x78), *(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8),param_1,param_2);
  return;
}


static lift_fn_register lift_reg_xpLibgpu_removeTexCache(0x3ed958UL, (void *)static_cast<void (*)(uint, void *)>(&xpLibgpu_removeTexCache));
