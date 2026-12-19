#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateParticle @ 0x416004

/* ss_FuncParticlePointGravity_updateParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void __thiscall
ss_FuncParticlePointGravity_updateParticle(FuncParticlePointGravity *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2,SsEffectRenderParticle *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar1 = (lift_f32lo(*(undefined8 *)(((unsigned char *)param_1) + 0xc)) +
          lift_f32lo(*(undefined8 *)(*(long *)(((unsigned char *)param_3) + 0x58) + 8))) -
          lift_f32lo(*(undefined8 *)(((unsigned char *)param_3) + 0x78));
  fVar2 = (lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)param_1) + 0xc))) +
          lift_f32hi((uint64_t)(*(undefined8 *)(*(long *)(((unsigned char *)param_3) + 0x58) + 8)))) -
          lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)param_3) + 0x78)));
  fVar3 = SQRT(fVar1 * fVar1 + fVar2 * fVar2);
  fVar4 = 0.0;
  if (fVar3 != 0.0) {
    fVar4 = 1.0 / fVar3;
  }
  *(ulong *)(((unsigned char *)param_3) + 0xd0) =
       CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)param_3) + 0xd0))) +
                fVar2 * fVar4 * *(float *)(((unsigned char *)param_1) + 0x14),
                lift_f32lo(*(undefined8 *)(((unsigned char *)param_3) + 0xd0)) + fVar1 * fVar4 * *(float *)(((unsigned char *)param_1) + 0x14))
  ;
  return;
}


static lift_fn_register lift_reg_ss_FuncParticlePointGravity_updateParticle(0x316004UL, (void *)static_cast<void (*)(FuncParticlePointGravity *, SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticlePointGravity_updateParticle));
