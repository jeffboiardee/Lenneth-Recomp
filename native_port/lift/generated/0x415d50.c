#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEffect @ 0x415d50

/* ss_FuncParticleElementAlphaFade_initalizeEffect(SsEffectElementBase*, SsEffectEmitter*)
    */

void __thiscall
ss_FuncParticleElementAlphaFade_initalizeEffect(FuncParticleElementAlphaFade *self,SsEffectElementBase *param_1,SsEffectEmitter *param_2)

{
  ((unsigned char *)param_2)[0x158] = (unsigned char)0x1;
  *(undefined4 *)(((unsigned char *)param_2) + 0x15c) = *(undefined4 *)(((unsigned char *)param_1) + 0x10);
  *(undefined4 *)(((unsigned char *)param_2) + 0x160) = *(undefined4 *)(((unsigned char *)param_1) + 0x14);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementAlphaFade_initalizeEffect(0x315d50UL, (void *)static_cast<void (*)(FuncParticleElementAlphaFade *, SsEffectElementBase *, SsEffectEmitter *)>(&ss_FuncParticleElementAlphaFade_initalizeEffect));
