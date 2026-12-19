#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setScrollMaxVal @ 0x4b456c

/* ScrollModule_setScrollMaxVal(int) */

void __thiscall ScrollModule_setScrollMaxVal(ScrollModule *self,int param_1)

{
  float fVar1;
  float fVar2;
  
  fVar2 = (float)param_1;
  if (*(float *)(((unsigned char *)self) + 0xe0) < fVar2) {
    *(float *)(((unsigned char *)self) + 0xe0) = fVar2;
    if ((*(FSprite **)(((unsigned char *)self) + 0x20) != (FSprite *)0x0) && (*(long *)(((unsigned char *)self) + 0xa0) == 0)) {
      fVar1 = *(float *)(((unsigned char *)self) + 200);
      *(float *)(((unsigned char *)self) + 0xac) = fVar2;
      FSprite_setScale(*(FSprite **)(((unsigned char *)self) + 0x20),1.0,
                        (fVar1 * (fVar1 / (fVar1 + fVar2)) * 0.9) / 12.0);
      ScrollModule_setScrollBarPos(self,*(float *)(((unsigned char *)self) + 0xdc));
    }
  }
  if (fVar2 < *(float *)(((unsigned char *)self) + 0xdc)) {
    *(float *)(((unsigned char *)self) + 0xdc) = fVar2;
  }
  return;
}


static lift_fn_register lift_reg_ScrollModule_setScrollMaxVal(0x3b456cUL, (void *)static_cast<void (*)(ScrollModule *, int)>(&ScrollModule_setScrollMaxVal));
