#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// vppspTitleSetDefaultRect @ 0x6eb63c

/* Title_vppspTitleSetDefaultRect() */

extern "C" void Title_vppspTitleSetDefaultRect(void)

{
  long lVar1;
  undefined8 local_38;
  undefined8 uStack_30;
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  local_38 = 0x11001e000000000;
  uStack_30 = 0xe0018a00000000;
  xpLibgpu_EnableFlg(8);
  xpLibgpu_EnableFlg(4);
  xpLibgpu_OffScreenRectSet((PS1_RECT *)&uStack_30,(PS1_RECT *)&local_38);
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_Title_vppspTitleSetDefaultRect(0x5eb63cUL, (void *)static_cast<void (*)()>(&Title_vppspTitleSetDefaultRect));
