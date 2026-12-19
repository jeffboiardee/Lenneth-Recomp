#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// EndRender @ 0x4dbc98

/* xpLibgpu_EndRender() */

undefined8 xpLibgpu_EndRender(void)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_g_DispMan_00bc2b20, 0, 8);
  if (*(int *)lift_load(&PTR_g_DispMan_00bc2b20, 0, 8) == 1) {
    *(undefined4 *)lift_load(&PTR_g_DispMan_00bc2b20, 0, 8) = 2;
    *(undefined4 *)(puVar1 + 0xc) = 1;
    return 1;
  }
  return 0;
}


static lift_fn_register lift_reg_xpLibgpu_EndRender(0x3dbc98UL, (void *)static_cast<undefined8 (*)()>(&xpLibgpu_EndRender));
