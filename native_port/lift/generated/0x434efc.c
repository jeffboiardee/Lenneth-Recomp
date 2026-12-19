#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Draw @ 0x434efc

/* CDLCPropBoard_Draw() */

void __thiscall CDLCPropBoard_Draw(CDLCPropBoard *self)

{
  float fVar1;
  
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x70) != (StInfoSSAE *)0x0) {
    fVar1 = 0.0;
    if (((unsigned char *)self)[0x68] != (unsigned char)0x0) {
      fVar1 = 1.0;
    }
    CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),fVar1);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
    fVar1 = 0.0;
    if (((unsigned char *)self)[0x68] != (unsigned char)0x0) {
      fVar1 = 1.0;
    }
    CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),fVar1);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x80) == (StInfoSSAE *)0x0) {
    return;
  }
  fVar1 = 0.0;
  if (((unsigned char *)self)[0x68] != (unsigned char)0x0) {
    fVar1 = 1.0;
  }
  CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),fVar1);
  return;
}


static lift_fn_register lift_reg_CDLCPropBoard_Draw(0x334efcUL, (void *)static_cast<void (*)(CDLCPropBoard *)>(&CDLCPropBoard_Draw));
