#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEffect @ 0x415e44

/* ss_FuncParticleElementSize_initalizeEffect(SsEffectElementBase*, SsEffectEmitter*) */

void __thiscall
ss_FuncParticleElementSize_initalizeEffect(FuncParticleElementSize *self,SsEffectElementBase *param_1,SsEffectEmitter *param_2)

{
  ((unsigned char *)param_2)[0x116] = (unsigned char)0x1;
  *(undefined4 *)(((unsigned char *)param_2) + 0x98) = *(undefined4 *)(((unsigned char *)param_1) + 0x10);
  *(float *)(((unsigned char *)param_2) + 0x118) = *(float *)(((unsigned char *)param_1) + 0x14) - *(float *)(((unsigned char *)param_1) + 0x10);
  *(undefined4 *)(((unsigned char *)param_2) + 0x9c) = *(undefined4 *)(((unsigned char *)param_1) + 0x1c);
  *(float *)(((unsigned char *)param_2) + 0x11c) = *(float *)(((unsigned char *)param_1) + 0x20) - *(float *)(((unsigned char *)param_1) + 0x1c);
  *(undefined4 *)(((unsigned char *)param_2) + 0x120) = *(undefined4 *)(((unsigned char *)param_1) + 0x28);
  *(float *)(((unsigned char *)param_2) + 0x124) = *(float *)(((unsigned char *)param_1) + 0x2c) - *(float *)(((unsigned char *)param_1) + 0x28);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementSize_initalizeEffect(0x315e44UL, (void *)static_cast<void (*)(FuncParticleElementSize *, SsEffectElementBase *, SsEffectEmitter *)>(&ss_FuncParticleElementSize_initalizeEffect));
