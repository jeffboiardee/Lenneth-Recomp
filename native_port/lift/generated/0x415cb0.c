#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long NEON_ucvtf(...);
// updateParticle @ 0x415cb0

/* ss_FuncParticleElementAlphaFade_updateParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void __thiscall
ss_FuncParticleElementAlphaFade_updateParticle(FuncParticleElementAlphaFade *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2,SsEffectRenderParticle *param_3)

{
  float fVar1;
  float fVar2;
  
  if (*(float *)(((unsigned char *)param_3) + 0x34) != 0.0) {
    fVar2 = *(float *)(((unsigned char *)param_1) + 0x10);
    fVar1 = (*(float *)(((unsigned char *)param_3) + 0x38) / *(float *)(((unsigned char *)param_3) + 0x34)) * 100.0;
    if (fVar2 <= fVar1) {
      fVar2 = *(float *)(((unsigned char *)param_1) + 0x14);
      if (fVar1 <= fVar2) {
        return;
      }
      if (100.0 <= fVar2) {
        ((unsigned char *)param_3)[0xab] = (unsigned char)0x0;
        return;
      }
      fVar2 = (fVar1 - fVar2) / (100.0 - fVar2);
      fVar1 = (float)NEON_ucvtf((uint)(byte)((unsigned char *)param_3)[0xab]);
    }
    else {
      fVar2 = (fVar2 - fVar1) / fVar2;
      fVar1 = (float)NEON_ucvtf((uint)(byte)((unsigned char *)param_3)[0xab]);
    }
    ((unsigned char *)param_3)[0xab] = SUB41((int)((1.0 - fVar2) * fVar1),0);
  }
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementAlphaFade_updateParticle(0x315cb0UL, (void *)static_cast<void (*)(FuncParticleElementAlphaFade *, SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticleElementAlphaFade_updateParticle));
