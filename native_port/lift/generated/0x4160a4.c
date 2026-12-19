#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEffect @ 0x4160a4

/* ss_FuncParticleInfiniteEmitEnabled_initalizeEffect(SsEffectElementBase*,
   SsEffectEmitter*) */

void __thiscall
ss_FuncParticleInfiniteEmitEnabled_initalizeEffect(FuncParticleInfiniteEmitEnabled *self,SsEffectElementBase *param_1,
          SsEffectEmitter *param_2)

{
  ((unsigned char *)param_2)[0x84] = (unsigned char)0x1;
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleInfiniteEmitEnabled_initalizeEffect(0x3160a4UL, (void *)static_cast<void (*)(FuncParticleInfiniteEmitEnabled *, SsEffectElementBase *, SsEffectEmitter *)>(&ss_FuncParticleInfiniteEmitEnabled_initalizeEffect));
