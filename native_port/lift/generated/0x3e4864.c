#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// adjustFrame @ 0x3e4864

/* CSprSSBP_StInfoSSAE_adjustFrame() */

void __thiscall CSprSSBP_StInfoSSAE_adjustFrame(StInfoSSAE *self)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  iVar1 = *(int *)(((unsigned char *)self) + 0x94);
  uVar3 = (uint)*(float *)(((unsigned char *)self) + 0x98);
  if (((unsigned char *)self)[0xa3] == (unsigned char)0x0) {
    if (((unsigned char *)self)[0xa2] == (unsigned char)0x0) {
      uVar4 = uVar3;
      if ((int)(iVar1 - 1U) <= (int)uVar3) {
        *(unsigned char *)((char *)((unsigned char *)self) + 0xa0) = 0x0;
        uVar4 = iVar1 - 1U;
      }
      goto LAB_003e48b4;
    }
    iVar5 = iVar1 + uVar3;
  }
  else {
    if (((unsigned char *)self)[0xa2] == (unsigned char)0x0) {
      uVar4 = iVar1 + ~uVar3;
      if ((int)(iVar1 + ~uVar3) < 0) {
        if (((unsigned char *)self)[0x1c] != (unsigned char)0x0) {
          if ((((unsigned char *)self)[0xa0] == (unsigned char)0x0) || (*(int *)(((unsigned char *)self) + 0x38) == *(int *)(((unsigned char *)self) + 0x24))) {
            uVar4 = 0;
            goto LAB_003e48b4;
          }
          CSprSSBP_StInfoSSAE_setAnimeInfo(self,*(int *)(((unsigned char *)self) + 0x24));
        }
        *(unsigned char *)((char *)((unsigned char *)self) + 0xa0) = 0x0;
        uVar4 = 0;
      }
      goto LAB_003e48b4;
    }
    iVar5 = 0;
    if (iVar1 != 0) {
      iVar5 = (int)uVar3 / iVar1;
    }
    iVar5 = ~(uVar3 - iVar5 * iVar1) + iVar1 * 2;
  }
  iVar2 = 0;
  if (iVar1 != 0) {
    iVar2 = iVar5 / iVar1;
  }
  uVar4 = iVar5 - iVar2 * iVar1;
LAB_003e48b4:
  *(uint *)(((unsigned char *)self) + 0x9c) = uVar4;
  return;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_adjustFrame(0x2e4864UL, (void *)static_cast<void (*)(StInfoSSAE *)>(&CSprSSBP_StInfoSSAE_adjustFrame));
