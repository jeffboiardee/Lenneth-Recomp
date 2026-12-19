#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEffect @ 0x41568c

/* ss_FuncParticleElementRotation_initalizeEffect(SsEffectElementBase*, SsEffectEmitter*)
    */

void __thiscall
ss_FuncParticleElementRotation_initalizeEffect(FuncParticleElementRotation *self,SsEffectElementBase *param_1,SsEffectEmitter *param_2)

{
  ((unsigned char *)param_2)[0xd8] = (unsigned char)0x1;
  *(undefined4 *)(((unsigned char *)param_2) + 0xdc) = *(undefined4 *)(((unsigned char *)param_1) + 0x10);
  *(float *)(((unsigned char *)param_2) + 0xe0) = *(float *)(((unsigned char *)param_1) + 0x14) - *(float *)(((unsigned char *)param_1) + 0x10);
  *(undefined4 *)(((unsigned char *)param_2) + 0xe4) = *(undefined4 *)(((unsigned char *)param_1) + 0x1c);
  *(float *)(((unsigned char *)param_2) + 0xe8) = *(float *)(((unsigned char *)param_1) + 0x20) - *(float *)(((unsigned char *)param_1) + 0x1c);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementRotation_initalizeEffect(0x31568cUL, (void *)static_cast<void (*)(FuncParticleElementRotation *, SsEffectElementBase *, SsEffectEmitter *)>(&ss_FuncParticleElementRotation_initalizeEffect));
