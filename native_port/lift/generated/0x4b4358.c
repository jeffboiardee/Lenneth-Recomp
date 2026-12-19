#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addScrollMaxVal @ 0x4b4358

/* ScrollModule_addScrollMaxVal(int) */

void __thiscall ScrollModule_addScrollMaxVal(ScrollModule *self,int param_1)

{
  float fVar1;
  float fVar2;
  
  if (0.0 < *(float *)(((unsigned char *)self) + 0xe0)) {
    fVar1 = *(float *)(((unsigned char *)self) + 0xe0) + (float)param_1;
    *(float *)(((unsigned char *)self) + 0xe0) = fVar1;
    if ((*(FSprite **)(((unsigned char *)self) + 0x20) != (FSprite *)0x0) && (*(long *)(((unsigned char *)self) + 0xa0) == 0)) {
      fVar2 = *(float *)(((unsigned char *)self) + 200);
      *(float *)(((unsigned char *)self) + 0xac) = fVar1;
      FSprite_setScale(*(FSprite **)(((unsigned char *)self) + 0x20),1.0,
                        (fVar2 * (fVar2 / (fVar1 + fVar2)) * 0.9) / 12.0);
      ScrollModule_setScrollBarPos(self,*(float *)(((unsigned char *)self) + 0xdc));
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_ScrollModule_addScrollMaxVal(0x3b4358UL, (void *)static_cast<void (*)(ScrollModule *, int)>(&ScrollModule_addScrollMaxVal));
