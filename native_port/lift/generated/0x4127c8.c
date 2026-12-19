#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setEffectData @ 0x4127c8

/* ss_SsEffectRenderV2_setEffectData(SsEffectModel*) */

void __thiscall ss_SsEffectRenderV2_setEffectData(SsEffectRenderV2 *self,SsEffectModel *param_1)

{
  *(SsEffectModel **)(((unsigned char *)self) + 8) = param_1;
                    /* WARNING: Could not recover jumptable at 0x004127d4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x78), self);
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_setEffectData(0x3127c8UL, (void *)static_cast<void (*)(SsEffectRenderV2 *, SsEffectModel *)>(&ss_SsEffectRenderV2_setEffectData));
