#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateForce @ 0x40f708

/* ss_SsEffectRenderParticle_updateForce(float) */

void __thiscall ss_SsEffectRenderParticle_updateForce(SsEffectRenderParticle *self,float param_1)

{
  undefined8 uVar1;
  undefined8 uVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  uVar2 = *(undefined8 *)(((unsigned char *)self) + 0xd0);
  uVar1 = *(undefined8 *)(((unsigned char *)self) + 0x78);
  *(undefined8 *)(((unsigned char *)self) + 200) = uVar2;
  fVar6 = lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0xc0)) * *(float *)(((unsigned char *)self) + 0xb4) +
          lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0xe8)) + lift_f32lo((uint64_t)(uVar2));
  fVar7 = lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0xc0))) * *(float *)(((unsigned char *)self) + 0xb4) +
          lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0xe8))) + lift_f32hi((uint64_t)(uVar2));
  *(undefined8 *)(((unsigned char *)self) + 0x70) = uVar1;
  if (((unsigned char *)self)[0xe4] == (unsigned char)0x0) {
    fVar5 = 0.0;
  }
  else {
    fVar5 = SQRT(fVar6 * fVar6 + fVar7 * fVar7);
    fVar3 = 0.0;
    if (fVar5 != 0.0) {
      fVar3 = 1.0 / fVar5;
    }
    fVar5 = fVar6 * fVar3 + fVar7 * fVar3 * 0.0;
    if (1.0 < fVar5) {
      fVar5 = 1.0;
    }
    if (fVar5 <= -1.0) {
      fVar5 = -1.0;
    }
    fVar4 = acosf(fVar5);
    fVar5 = 6.2831855 - fVar4;
    if (0.0 <= fVar7 * fVar3 - fVar6 * fVar3 * 0.0) {
      fVar5 = fVar4;
    }
    fVar5 = fVar5 + -1.5707964;
  }
  *(float *)(((unsigned char *)self) + 0xe0) = fVar5;
  *(ulong *)(((unsigned char *)self) + 0x78) =
       CONCAT44(fVar7 * param_1 + *(float *)(((unsigned char *)self) + 0x7c),fVar6 * param_1 + lift_f32lo((uint64_t)(uVar1)));
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderParticle_updateForce(0x30f708UL, (void *)static_cast<void (*)(SsEffectRenderParticle *, float)>(&ss_SsEffectRenderParticle_updateForce));
