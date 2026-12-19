#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEmmiter @ 0x41544c

/* ss_FuncParticleElementRndSeedChange_initalizeEmmiter(SsEffectElementBase*,
   SsEffectRenderEmitter*) */

void __thiscall
ss_FuncParticleElementRndSeedChange_initalizeEmmiter(FuncParticleElementRndSeedChange *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2)

{
  SsEffectRenderEmitter_setMySeed(param_2,*(uint *)(((unsigned char *)param_1) + 0xc));
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementRndSeedChange_initalizeEmmiter(0x31544cUL, (void *)static_cast<void (*)(FuncParticleElementRndSeedChange *, SsEffectElementBase *, SsEffectRenderEmitter *)>(&ss_FuncParticleElementRndSeedChange_initalizeEmmiter));
