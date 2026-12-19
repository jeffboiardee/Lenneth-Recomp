#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addFLabel @ 0x4b49d4

/* ScrollModule_addFLabel(FLabel*) */

void __thiscall ScrollModule_addFLabel(ScrollModule *self,FLabel *param_1)

{
  undefined8 *puVar1;
  long lVar2;
  float fVar3;
  FLabel *local_30;
  long local_28;
  
  lVar2 = tpidr_el0;
  local_28 = *(long *)(lVar2 + 0x28);
  puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x80));
  local_30 = (FLabel *)(param_1);
  if (puVar1 == *(undefined8 **)(((unsigned char *)self) + 0x88)) {
    lift_vector_push_back<FLabel*>((void *)(((unsigned char *)self) + 0x78),&local_30);
  }
  else {
    *puVar1 = (undefined8)(param_1);
    *(undefined8 **)(((unsigned char *)self) + 0x80) = puVar1 + 1;
  }
  fVar3 = *(float *)(((unsigned char *)self) + 0xc0) + *(float *)(((unsigned char *)self) + 200) * -0.5;
  if ((719.0 - *(float *)(((unsigned char *)local_30) + 0x5c) <= fVar3) &&
     (fVar3 = fVar3 - (719.0 - *(float *)(((unsigned char *)local_30) + 0x5c)), *(float *)(((unsigned char *)self) + 0xe0) < fVar3)) {
    *(float *)(((unsigned char *)self) + 0xe0) = fVar3;
  }
  if (*(long *)(lVar2 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ScrollModule_addFLabel(0x3b49d4UL, (void *)static_cast<void (*)(ScrollModule *, FLabel *)>(&ScrollModule_addFLabel));
