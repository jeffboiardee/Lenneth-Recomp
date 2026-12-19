#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// OffScreenRectSet @ 0x4ed318

/* xpLibgpu_OffScreenRectSet(PS1_RECT const*, PS1_RECT const*) */

void xpLibgpu_OffScreenRectSet(PS1_RECT *param_1,PS1_RECT *param_2)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_g_VramMan_00bbfef0, 0, 8);
  if (param_1 != (PS1_RECT *)0x0) {
    *(undefined8 *)((*(unsigned char **)&PTR_g_VramMan_00bbfef0) + 0x10) = *(undefined8 *)param_1;
  }
  if (param_2 != (PS1_RECT *)0x0) {
    *(undefined8 *)(puVar1 + 0x18) = *(undefined8 *)param_2;
  }
  return;
}


static lift_fn_register lift_reg_xpLibgpu_OffScreenRectSet(0x3ed318UL, (void *)static_cast<void (*)(PS1_RECT *, PS1_RECT *)>(&xpLibgpu_OffScreenRectSet));
