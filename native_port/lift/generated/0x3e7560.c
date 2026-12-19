#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetKeyLock @ 0x3e7560

/* CSprSSBP_StInfoSSAE_SetKeyLock(bool, bool) */

void __thiscall CSprSSBP_StInfoSSAE_SetKeyLock(StInfoSSAE *self,bool param_1,bool param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (param_1) {
    if (((unsigned char *)self)[0x29] == (unsigned char)0x0) {
      *(unsigned char *)((char *)((unsigned char *)self) + 0x29) = 0x1;
    }
    if (param_2) {
      CSprSSBP_StInfoSSAE_setAnimeInfo(self,*(int *)(((unsigned char *)self) + 0x20));
      *(undefined4 *)(((unsigned char *)self) + 0x98) = 0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0xa0) = 0x1;
      *(undefined2 *)(((unsigned char *)self) + 0xa2) = 0;
      return;
    }
    return;
  }
  if (((unsigned char *)self)[0x29] == (unsigned char)0x0) {
    return;
  }
  iVar1 = *(int *)(((unsigned char *)self) + 0x94);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x29) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xa0) = 0x1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xa3) = 0x1;
  *(undefined4 *)(((unsigned char *)self) + 0x98) = 0;
  if (((unsigned char *)self)[0xa2] == (unsigned char)0x0) {
    iVar3 = iVar1 + -1;
    if (iVar3 < 0) {
      if (((unsigned char *)self)[0x1c] != (unsigned char)0x0) {
        if (*(int *)(((unsigned char *)self) + 0x38) == *(int *)(((unsigned char *)self) + 0x24)) {
          iVar3 = 0;
          goto LAB_003e7620;
        }
        CSprSSBP_StInfoSSAE_setAnimeInfo(self,*(int *)(((unsigned char *)self) + 0x24));
      }
      iVar3 = 0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0xa0) = 0x0;
    }
  }
  else {
    iVar3 = iVar1 * 2 + -1;
    iVar2 = 0;
    if (iVar1 != 0) {
      iVar2 = iVar3 / iVar1;
    }
    iVar3 = iVar3 - iVar2 * iVar1;
  }
LAB_003e7620:
  *(int *)(((unsigned char *)self) + 0x9c) = iVar3;
  return;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_SetKeyLock(0x2e7560UL, (void *)static_cast<void (*)(StInfoSSAE *, bool, bool)>(&CSprSSBP_StInfoSSAE_SetKeyLock));
