#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateParticle @ 0x415b7c

/* ss_FuncParticleElementTransColor_updateParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void __thiscall
ss_FuncParticleElementTransColor_updateParticle(FuncParticleElementTransColor *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2,SsEffectRenderParticle *param_3)

{
  float fVar1;
  
  fVar1 = *(float *)(((unsigned char *)param_3) + 0x38) / *(float *)(((unsigned char *)param_3) + 0x34);
  if (1.0 < fVar1) {
    fVar1 = 1.0;
  }
  ((unsigned char *)param_3)[0xab] =
       SUB41((int)(fVar1 * (float)(int)((uint)(byte)((unsigned char *)param_3)[0xb3] - (uint)(byte)((unsigned char *)param_3)[0xaf]) +
                  (float)(uint)(byte)((unsigned char *)param_3)[0xaf]),0);
  ((unsigned char *)param_3)[0xa8] =
       SUB41((int)(fVar1 * (float)(int)((uint)(byte)((unsigned char *)param_3)[0xb0] - (uint)(byte)((unsigned char *)param_3)[0xac]) +
                  (float)(uint)(byte)((unsigned char *)param_3)[0xac]),0);
  ((unsigned char *)param_3)[0xa9] =
       SUB41((int)(fVar1 * (float)(int)((uint)(byte)((unsigned char *)param_3)[0xb1] - (uint)(byte)((unsigned char *)param_3)[0xad]) +
                  (float)(uint)(byte)((unsigned char *)param_3)[0xad]),0);
  ((unsigned char *)param_3)[0xaa] =
       SUB41((int)(fVar1 * (float)(int)((uint)(byte)((unsigned char *)param_3)[0xb2] - (uint)(byte)((unsigned char *)param_3)[0xae]) +
                  (float)(uint)(byte)((unsigned char *)param_3)[0xae]),0);
  return;
}

static lift_fn_register lift_reg_ss_FuncParticleElementTransColor_updateParticle_315b7c(0x315b7cUL, (void *)static_cast<void (*)(FuncParticleElementTransColor *, SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticleElementTransColor_updateParticle));
