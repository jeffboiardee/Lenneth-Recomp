#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addButtonOnly @ 0x4b46b0

/* ScrollModule_addButtonOnly(CSprSSBP::StInfoSSAE*) */

void __thiscall ScrollModule_addButtonOnly(ScrollModule *self,StInfoSSAE *param_1)

{
  undefined8 *puVar1;
  long lVar2;
  StInfoSSAE *local_30;
  long local_28;
  
  lVar2 = tpidr_el0;
  local_28 = *(long *)(lVar2 + 0x28);
  puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x50));
  local_30 = (StInfoSSAE *)(param_1);
  if (puVar1 == *(undefined8 **)(((unsigned char *)self) + 0x58)) {
    lift_vector_push_back<CSprSSBP::StInfoSSAE*>((void *)
               (((unsigned char *)self) + 0x48),&local_30);
  }
  else {
    *puVar1 = (undefined8)(param_1);
    *(undefined8 **)(((unsigned char *)self) + 0x50) = puVar1 + 1;
  }
  if (*(long *)(lVar2 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ScrollModule_addButtonOnly(0x3b46b0UL, (void *)static_cast<void (*)(ScrollModule *, StInfoSSAE *)>(&ScrollModule_addButtonOnly));
