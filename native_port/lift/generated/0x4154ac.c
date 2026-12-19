#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateEmmiter @ 0x4154ac

/* ss_FuncParticleElementDelay_updateEmmiter(SsEffectElementBase*, SsEffectRenderEmitter*)
    */

void __thiscall
ss_FuncParticleElementDelay_updateEmmiter(FuncParticleElementDelay *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2)

{
  if ((float)*(int *)(((unsigned char *)param_1) + 0xc) <= *(float *)(((unsigned char *)param_2) + 0x38)) {
    ((unsigned char *)param_2)[0x100] = (unsigned char)0x1;
  }
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementDelay_updateEmmiter(0x3154acUL, (void *)static_cast<void (*)(FuncParticleElementDelay *, SsEffectElementBase *, SsEffectRenderEmitter *)>(&ss_FuncParticleElementDelay_updateEmmiter));
