#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEffect @ 0x416088

/* ss_FuncParticleTurnToDirectionEnabled_initalizeEffect(SsEffectElementBase*,
   SsEffectEmitter*) */

void __thiscall
ss_FuncParticleTurnToDirectionEnabled_initalizeEffect(FuncParticleTurnToDirectionEnabled *self,SsEffectElementBase *param_1,
          SsEffectEmitter *param_2)

{
  ((unsigned char *)param_2)[0x170] = (unsigned char)0x1;
  *(undefined4 *)(((unsigned char *)param_2) + 0x174) = *(undefined4 *)(((unsigned char *)param_1) + 0xc);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleTurnToDirectionEnabled_initalizeEffect(0x316088UL, (void *)static_cast<void (*)(FuncParticleTurnToDirectionEnabled *, SsEffectElementBase *, SsEffectEmitter *)>(&ss_FuncParticleTurnToDirectionEnabled_initalizeEffect));
