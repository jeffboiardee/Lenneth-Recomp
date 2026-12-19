#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addButton @ 0x4b6104

/* LoopScrollAttachment_addButton(CSprSSBP::StInfoSSAE*, int) */

void __thiscall
LoopScrollAttachment_addButton(LoopScrollAttachment *self,StInfoSSAE *param_1,int param_2)

{
  undefined8 *puVar1;
  long lVar2;
  StInfoSSAE *local_30;
  long local_28;
  
  lVar2 = tpidr_el0;
  local_28 = *(long *)(lVar2 + 0x28);
  puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x10));
  local_30 = (StInfoSSAE *)(param_1);
  if (puVar1 == *(undefined8 **)(((unsigned char *)self) + 0x18)) {
    lift_vector_push_back<LoopScrollAttachment::LOOP_BUTTON>((void
                *)(((unsigned char *)self) + 8),(LOOP_BUTTON *)&local_30);
  }
  else {
    *puVar1 = (undefined8)(param_1);
    *(undefined8 **)(((unsigned char *)self) + 0x10) = puVar1 + 1;
  }
  if (*(long *)(lVar2 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_LoopScrollAttachment_addButton(0x3b6104UL, (void *)static_cast<void (*)(LoopScrollAttachment *, StInfoSSAE *, int)>(&LoopScrollAttachment_addButton));
