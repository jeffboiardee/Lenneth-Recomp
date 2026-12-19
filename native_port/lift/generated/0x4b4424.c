#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setScrollBarPos @ 0x4b4424

/* ScrollModule_setScrollBarPos(float) */

void __thiscall ScrollModule_setScrollBarPos(ScrollModule *self,float param_1)

{
  float fVar1;
  float fVar2;
  
  *(float *)(((unsigned char *)self) + 0xa8) = param_1;
  fVar2 = *(float *)(((unsigned char *)self) + 200);
  FSprite_setPosition(*(FSprite **)(((unsigned char *)self) + 0x18),
             *(float *)(((unsigned char *)self) + 0xe8) + *(float *)(((unsigned char *)self) + 0xbc) + *(float *)(((unsigned char *)self) + 0xc4) * 0.5,
             (*(float *)(((unsigned char *)self) + 0xc0) + 12.0 + fVar2 * 0.9 * 0.5) -
             (param_1 / *(float *)(((unsigned char *)self) + 0xac)) *
             (fVar2 * 0.9 - fVar2 * (fVar2 / (fVar2 + *(float *)(((unsigned char *)self) + 0xac))) * 0.9));
  fVar2 = *(float *)(((unsigned char *)self) + 200);
  FSprite_setPosition(*(FSprite **)(((unsigned char *)self) + 0x20),
             *(float *)(((unsigned char *)self) + 0xe8) + *(float *)(((unsigned char *)self) + 0xbc) + *(float *)(((unsigned char *)self) + 0xc4) * 0.5,
             (*(float *)(((unsigned char *)self) + 0xc0) + fVar2 * 0.9 * 0.5) -
             (param_1 / *(float *)(((unsigned char *)self) + 0xac)) *
             (fVar2 * 0.9 - fVar2 * (fVar2 / (fVar2 + *(float *)(((unsigned char *)self) + 0xac))) * 0.9));
  fVar1 = *(float *)(((unsigned char *)self) + 200);
  fVar2 = fVar1 * (fVar1 / (fVar1 + *(float *)(((unsigned char *)self) + 0xac))) * 0.9;
  FSprite_setPosition(*(FSprite **)(((unsigned char *)self) + 0x28),
             *(float *)(((unsigned char *)self) + 0xe8) + *(float *)(((unsigned char *)self) + 0xbc) + *(float *)(((unsigned char *)self) + 0xc4) * 0.5,
             ((*(float *)(((unsigned char *)self) + 0xc0) + fVar1 * 0.9 * 0.5) -
             (param_1 / *(float *)(((unsigned char *)self) + 0xac)) * (fVar1 * 0.9 - fVar2)) - fVar2);
  return;
}


static lift_fn_register lift_reg_ScrollModule_setScrollBarPos(0x3b4424UL, (void *)static_cast<void (*)(ScrollModule *, float)>(&ScrollModule_setScrollBarPos));
