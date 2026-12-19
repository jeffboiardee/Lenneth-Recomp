#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setScrollBarScale @ 0x4b43e4

/* ScrollModule_setScrollBarScale(float) */

void __thiscall ScrollModule_setScrollBarScale(ScrollModule *self,float param_1)

{
  float fVar1;
  
  fVar1 = *(float *)(((unsigned char *)self) + 200);
  *(float *)(((unsigned char *)self) + 0xac) = param_1;
  FSprite_setScale(*(FSprite **)(((unsigned char *)self) + 0x20),1.0,
                    (fVar1 * (fVar1 / (fVar1 + param_1)) * 0.9) / 12.0);
  return;
}


static lift_fn_register lift_reg_ScrollModule_setScrollBarScale(0x3b43e4UL, (void *)static_cast<void (*)(ScrollModule *, float)>(&ScrollModule_setScrollBarScale));
