#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addButton @ 0x4b48c0

/* ScrollModule_addButton(CSprSSBP::StInfoSSAE*) */

void __thiscall ScrollModule_addButton(ScrollModule *self,StInfoSSAE *param_1)

{
  undefined8 *puVar1;
  long lVar2;
  float fVar3;
  float fVar4;
  float fVar5;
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
  fVar3 = *(float *)(((unsigned char *)self) + 200);
  fVar4 = *(float *)(((unsigned char *)self) + 0xc0) - fVar3 * 0.5;
  fVar5 = 719.0 - (*(float *)(((unsigned char *)local_30) + 0x4c) +
                  ABS(*(float *)(((unsigned char *)local_30) + 0x80) - *(float *)(((unsigned char *)local_30) + 0x74)) * 0.5);
  if ((fVar5 <= fVar4) && (fVar4 = fVar4 - fVar5, *(float *)(((unsigned char *)self) + 0xe0) < fVar4)) {
    *(float *)(((unsigned char *)self) + 0xe0) = fVar4;
    if ((*(FSprite **)(((unsigned char *)self) + 0x20) != (FSprite *)0x0) && (*(long *)(((unsigned char *)self) + 0xa0) == 0)) {
      *(float *)(((unsigned char *)self) + 0xac) = fVar4;
      FSprite_setScale(*(FSprite **)(((unsigned char *)self) + 0x20),1.0,
                        (fVar3 * (fVar3 / (fVar3 + fVar4)) * 0.9) / 12.0);
      ScrollModule_setScrollBarPos(self,*(float *)(((unsigned char *)self) + 0xdc));
    }
  }
  if (*(long *)(lVar2 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ScrollModule_addButton(0x3b48c0UL, (void *)static_cast<void (*)(ScrollModule *, StInfoSSAE *)>(&ScrollModule_addButton));
