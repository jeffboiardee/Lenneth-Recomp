#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEffect @ 0x415860

/* ss_FuncParticleElementTangentialAcceleration_initalizeEffect(SsEffectElementBase*,
   SsEffectEmitter*) */

void __thiscall
ss_FuncParticleElementTangentialAcceleration_initalizeEffect(FuncParticleElementTangentialAcceleration *self,SsEffectElementBase *param_1,
          SsEffectEmitter *param_2)

{
  ((unsigned char *)param_2)[0xf8] = (unsigned char)0x1;
  *(undefined4 *)(((unsigned char *)param_2) + 0xfc) = *(undefined4 *)(((unsigned char *)param_1) + 0x10);
  *(float *)(((unsigned char *)param_2) + 0x100) = *(float *)(((unsigned char *)param_1) + 0x14) - *(float *)(((unsigned char *)param_1) + 0x10);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementTangentialAcceleration_initalizeEffect(0x315860UL, (void *)static_cast<void (*)(FuncParticleElementTangentialAcceleration *, SsEffectElementBase *, SsEffectEmitter *)>(&ss_FuncParticleElementTangentialAcceleration_initalizeEffect));
