#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEffect @ 0x415748

/* ss_FuncParticleElementRotationTrans_initalizeEffect(SsEffectElementBase*,
   SsEffectEmitter*) */

void __thiscall
ss_FuncParticleElementRotationTrans_initalizeEffect(FuncParticleElementRotationTrans *self,SsEffectElementBase *param_1,
          SsEffectEmitter *param_2)

{
  ((unsigned char *)param_2)[0xec] = (unsigned char)0x1;
  *(undefined4 *)(((unsigned char *)param_2) + 0xf0) = *(undefined4 *)(((unsigned char *)param_1) + 0xc);
  *(float *)(((unsigned char *)param_2) + 0xf4) = *(float *)(((unsigned char *)param_1) + 0x10) / 100.0;
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementRotationTrans_initalizeEffect(0x315748UL, (void *)static_cast<void (*)(FuncParticleElementRotationTrans *, SsEffectElementBase *, SsEffectEmitter *)>(&ss_FuncParticleElementRotationTrans_initalizeEffect));
