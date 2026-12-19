#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateDelta @ 0x40f690

/* ss_SsEffectRenderParticle_updateDelta(float) */

void __thiscall ss_SsEffectRenderParticle_updateDelta(SsEffectRenderParticle *self,float param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar2 = *(float *)(((unsigned char *)self) + 0x38);
  fVar4 = *(float *)(((unsigned char *)self) + 0x78);
  fVar3 = *(float *)(((unsigned char *)self) + 0x7c);
  *(float *)(((unsigned char *)self) + 0x38) = fVar2 + param_1;
  *(float *)(((unsigned char *)self) + 0x80) = *(float *)(((unsigned char *)self) + 0x80) + *(float *)(((unsigned char *)self) + 0x84) * param_1;
  fVar1 = SQRT(fVar4 * fVar4 + fVar3 * fVar3);
  *(float *)(((unsigned char *)self) + 0x3c) = *(float *)(((unsigned char *)self) + 0x34) - (fVar2 + param_1);
  fVar2 = 0.0;
  if (fVar1 != 0.0) {
    fVar2 = 1.0 / fVar1;
  }
  *(float *)(((unsigned char *)self) + 0xe8) =
       *(float *)(((unsigned char *)self) + 0xd8) * fVar4 * fVar2 - *(float *)(((unsigned char *)self) + 0xdc) * fVar3 * fVar2;
  *(float *)(((unsigned char *)self) + 0xec) =
       *(float *)(((unsigned char *)self) + 0xd8) * fVar3 * fVar2 + *(float *)(((unsigned char *)self) + 0xdc) * fVar4 * fVar2;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderParticle_updateDelta(0x30f690UL, (void *)static_cast<void (*)(SsEffectRenderParticle *, float)>(&ss_SsEffectRenderParticle_updateDelta));
