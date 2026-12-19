#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEffect @ 0x415500

/* ss_FuncParticleElementGravity_initalizeEffect(SsEffectElementBase*, SsEffectEmitter*)
    */

void __thiscall
ss_FuncParticleElementGravity_initalizeEffect(FuncParticleElementGravity *self,SsEffectElementBase *param_1,SsEffectEmitter *param_2)

{
  ((unsigned char *)param_2)[0xb8] = (unsigned char)0x1;
  *(undefined8 *)(((unsigned char *)param_2) + 0xbc) = *(undefined8 *)(((unsigned char *)param_1) + 0xc);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementGravity_initalizeEffect(0x315500UL, (void *)static_cast<void (*)(FuncParticleElementGravity *, SsEffectElementBase *, SsEffectEmitter *)>(&ss_FuncParticleElementGravity_initalizeEffect));
