#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEmmiter @ 0x415484

/* ss_FuncParticleElementDelay_initalizeEmmiter(SsEffectElementBase*,
   SsEffectRenderEmitter*) */

void __thiscall
ss_FuncParticleElementDelay_initalizeEmmiter(FuncParticleElementDelay *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2)

{
  int iVar1;
  float fVar2;
  
  fVar2 = *(float *)(((unsigned char *)param_2) + 0x34);
  *(undefined4 *)(((unsigned char *)param_2) + 0xc4) = *(undefined4 *)(((unsigned char *)param_1) + 0xc);
  iVar1 = *(int *)(((unsigned char *)param_1) + 0xc);
  ((unsigned char *)param_2)[0x100] = (unsigned char)0x0;
  *(float *)(((unsigned char *)param_2) + 0x34) = fVar2 + (float)iVar1;
  *(float *)(((unsigned char *)param_2) + 0x3c) = fVar2 + (float)iVar1;
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementDelay_initalizeEmmiter(0x315484UL, (void *)static_cast<void (*)(FuncParticleElementDelay *, SsEffectElementBase *, SsEffectRenderEmitter *)>(&ss_FuncParticleElementDelay_initalizeEmmiter));
