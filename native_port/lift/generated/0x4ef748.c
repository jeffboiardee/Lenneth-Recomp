// NOTE: hand-fixed: 1 virtual call(s) had dropped the receiver; it is passed again.
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x4ef748

/* xpLibgpu_initvars_init() */

extern "C" void xpLibgpu_initvars_init(void)

{
  if (*(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) != (long *)0x0) {
    lift_icall((void *)(**(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8) + 0x60), *(long **)lift_load(&PTR_g_texClutMgr_00bc3f28, 0, 8));
  }
  *(undefined4 *)((*(unsigned char **)&PTR_g_DispMan_00bc2b20) + 0xc) = 0;
  return;
}


static lift_fn_register lift_reg_xpLibgpu_initvars_init(0x3ef748UL, (void *)static_cast<void (*)()>(&xpLibgpu_initvars_init));
