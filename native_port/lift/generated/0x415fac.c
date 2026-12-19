#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEffect @ 0x415fac

/* ss_FuncParticleElementTransSize_initalizeEffect(SsEffectElementBase*, SsEffectEmitter*)
    */

void __thiscall
ss_FuncParticleElementTransSize_initalizeEffect(FuncParticleElementTransSize *self,SsEffectElementBase *param_1,SsEffectEmitter *param_2)

{
  ((unsigned char *)param_2)[0x128] = (unsigned char)0x1;
  *(undefined4 *)(((unsigned char *)param_2) + 300) = *(undefined4 *)(((unsigned char *)param_1) + 0x10);
  *(float *)(((unsigned char *)param_2) + 0x134) = *(float *)(((unsigned char *)param_1) + 0x14) - *(float *)(((unsigned char *)param_1) + 0x10);
  *(undefined4 *)(((unsigned char *)param_2) + 0x130) = *(undefined4 *)(((unsigned char *)param_1) + 0x1c);
  *(float *)(((unsigned char *)param_2) + 0x138) = *(float *)(((unsigned char *)param_1) + 0x20) - *(float *)(((unsigned char *)param_1) + 0x1c);
  *(undefined4 *)(((unsigned char *)param_2) + 0x13c) = *(undefined4 *)(((unsigned char *)param_1) + 0x28);
  *(float *)(((unsigned char *)param_2) + 0x140) = *(float *)(((unsigned char *)param_1) + 0x2c) - *(float *)(((unsigned char *)param_1) + 0x28);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementTransSize_initalizeEffect(0x315facUL, (void *)static_cast<void (*)(FuncParticleElementTransSize *, SsEffectElementBase *, SsEffectEmitter *)>(&ss_FuncParticleElementTransSize_initalizeEffect));
