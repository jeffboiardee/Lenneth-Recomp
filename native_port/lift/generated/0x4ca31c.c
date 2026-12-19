#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addLoopScrollSsaeData @ 0x4ca31c

/* CommonDialog_addLoopScrollSsaeData(CSprSSBP::StInfoSSAE*) */

void __thiscall CommonDialog_addLoopScrollSsaeData(CommonDialog *self,StInfoSSAE *param_1)

{
  long lVar1;
  undefined8 *puVar2;
  StInfoSSAE *local_38;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  uStack_30 = 0xffffffff;
  puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x2a8));
  local_38 = (StInfoSSAE *)(param_1);
  if (puVar2 == *(undefined8 **)(((unsigned char *)self) + 0x2b0)) {
    lift_vector_push_back<CommonDialog_ADD_SSAE_DATA>((void
                *)(((unsigned char *)self) + 0x2a0),(CommonDialog_ADD_SSAE_DATA *)&local_38);
  }
  else {
    puVar2[1] = (undefined8)(CONCAT44(uStack_2c,0xffffffff));
    *puVar2 = (undefined8)(param_1);
    *(undefined8 **)(((unsigned char *)self) + 0x2a8) = puVar2 + 2;
  }
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_addLoopScrollSsaeData(0x3ca31cUL, (void *)static_cast<void (*)(CommonDialog *, StInfoSSAE *)>(&CommonDialog_addLoopScrollSsaeData));
