#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x40f5e4

/* ss_SsEffectRenderParticle_update(float) */

void __thiscall ss_SsEffectRenderParticle_update(SsEffectRenderParticle *self,float param_1)

{
  undefined4 uVar1;
  undefined4 in_register_00005004;
  
  if (((unsigned char *)self)[0x31] != (unsigned char)0x0) {
    *(undefined8 *)(((unsigned char *)self) + 8) = *(undefined8 *)(((unsigned char *)self) + 0x78);
    *(undefined8 *)(((unsigned char *)self) + 0x18) = *(undefined8 *)(*(long *)(((unsigned char *)self) + 0x20) + 0x18);
    uVar1 = *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x20) + 0x44);
    *(undefined4 *)(((unsigned char *)self) + 0xa8) = *(undefined4 *)(((unsigned char *)self) + 0xac);
    *(undefined4 *)(((unsigned char *)self) + 0x44) = uVar1;
    if (*(long *)(((unsigned char *)self) + 0x58) != 0) {
      lift_icall((void *)(*(long *)((unsigned char *)self) + 0x40), self);
      if (*(SsEffectBehavior **)(((unsigned char *)self) + 0x60) != (SsEffectBehavior *)0x0) {
        SsEffectFunctionExecuter_updateParticle(*(SsEffectBehavior **)(((unsigned char *)self) + 0x60),*(SsEffectRenderEmitter **)(((unsigned char *)self) + 0x58),self
                  );
      }
      lift_icall((void *)(*(long *)((unsigned char *)self) + 0x48), CONCAT44(in_register_00005004,param_1),self);
      if (0.0 < *(float *)(*(long *)(((unsigned char *)self) + 0x20) + 0x3c)) {
        *(undefined8 *)(((unsigned char *)self) + 8) = *(undefined8 *)(((unsigned char *)self) + 0x78);
      }
    }
  }
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderParticle_update(0x30f5e4UL, (void *)static_cast<void (*)(SsEffectRenderParticle *, float)>(&ss_SsEffectRenderParticle_update));
