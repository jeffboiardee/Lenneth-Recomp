#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEffect @ 0x4154cc

/* ss_FuncParticleElementDelay_initalizeEffect(SsEffectElementBase*, SsEffectEmitter*) */

void __thiscall
ss_FuncParticleElementDelay_initalizeEffect(FuncParticleElementDelay *self,SsEffectElementBase *param_1,SsEffectEmitter *param_2)

{
  *(float *)(((unsigned char *)param_2) + 0x144) = (float)*(int *)(((unsigned char *)param_1) + 0xc);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementDelay_initalizeEffect(0x3154ccUL, (void *)static_cast<void (*)(FuncParticleElementDelay *, SsEffectElementBase *, SsEffectEmitter *)>(&ss_FuncParticleElementDelay_initalizeEffect));
