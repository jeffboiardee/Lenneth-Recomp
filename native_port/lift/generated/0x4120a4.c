#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getParticleDataFromID @ 0x4120a4

/* ss_SsEffectEmitter_getParticleDataFromID(int) */

long __thiscall ss_SsEffectEmitter_getParticleDataFromID(SsEffectEmitter *self,int param_1)

{
  return *(long *)(((unsigned char *)self) + 0x1c0) + (long)param_1 * 0x20;
}


static lift_fn_register lift_reg_ss_SsEffectEmitter_getParticleDataFromID(0x3120a4UL, (void *)static_cast<long (*)(SsEffectEmitter *, int)>(&ss_SsEffectEmitter_getParticleDataFromID));
