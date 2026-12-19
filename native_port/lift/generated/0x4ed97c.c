#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeClutCache @ 0x4ed97c

/* xpLibgpu_removeClutCache(unsigned int, unsigned int const*) */

void xpLibgpu_removeClutCache(uint param_1,uint *param_2)

{
                    /* WARNING: Could not recover jumptable at 0x004ed99c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(**(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) + 0x80), *(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8),param_1,param_2);
  return;
}


static lift_fn_register lift_reg_xpLibgpu_removeClutCache(0x3ed97cUL, (void *)static_cast<void (*)(uint, uint *)>(&xpLibgpu_removeClutCache));
