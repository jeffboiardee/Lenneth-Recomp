#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEffect @ 0x416058

/* ss_FuncParticlePointGravity_initalizeEffect(SsEffectElementBase*, SsEffectEmitter*) */

void __thiscall
ss_FuncParticlePointGravity_initalizeEffect(FuncParticlePointGravity *self,SsEffectElementBase *param_1,SsEffectEmitter *param_2)

{
  ((unsigned char *)param_2)[0x148] = (unsigned char)0x1;
  *(undefined8 *)(((unsigned char *)param_2) + 0x14c) = *(undefined8 *)(((unsigned char *)param_1) + 0xc);
  *(undefined4 *)(((unsigned char *)param_2) + 0x154) = *(undefined4 *)(((unsigned char *)param_1) + 0x14);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticlePointGravity_initalizeEffect(0x316058UL, (void *)static_cast<void (*)(FuncParticlePointGravity *, SsEffectElementBase *, SsEffectEmitter *)>(&ss_FuncParticlePointGravity_initalizeEffect));
