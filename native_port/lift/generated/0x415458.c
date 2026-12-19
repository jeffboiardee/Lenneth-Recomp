#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEffect @ 0x415458

/* ss_FuncParticleElementRndSeedChange_initalizeEffect(SsEffectElementBase*,
   SsEffectEmitter*) */

void __thiscall
ss_FuncParticleElementRndSeedChange_initalizeEffect(FuncParticleElementRndSeedChange *self,SsEffectElementBase *param_1,
          SsEffectEmitter *param_2)

{
  ((unsigned char *)param_2)[0x178] = (unsigned char)0x1;
  *(int *)(((unsigned char *)param_2) + 0x17c) = *(int *)(((unsigned char *)param_1) + 0xc) + 0x1d95;
  *(int *)(((unsigned char *)param_2) + 0x184) = *(int *)(((unsigned char *)param_1) + 0xc) + 0x1d95;
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementRndSeedChange_initalizeEffect(0x315458UL, (void *)static_cast<void (*)(FuncParticleElementRndSeedChange *, SsEffectElementBase *, SsEffectEmitter *)>(&ss_FuncParticleElementRndSeedChange_initalizeEffect));
