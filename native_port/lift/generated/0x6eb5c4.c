#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// vppspTitleSetUserRect @ 0x6eb5c4

/* Title_vppspTitleSetUserRect(bool) */

void Title_vppspTitleSetUserRect(bool param_1)

{
  long lVar1;
  undefined8 local_30;
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  local_30 = 0xe0018a00000000;
  if (param_1) {
    local_30 = 0xe0018a00100000;
  }
  xpLibgpu_EnableFlg(8);
  xpLibgpu_EnableFlg(4);
  xpLibgpu_OffScreenRectSet((PS1_RECT *)&DAT_00a1abd4,(PS1_RECT *)&local_30);
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_Title_vppspTitleSetUserRect(0x5eb5c4UL, (void *)static_cast<void (*)(bool)>(&Title_vppspTitleSetUserRect));
