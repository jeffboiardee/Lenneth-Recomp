#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x40f40c

/* ss_SsEffectRenderEmitter_update(float) */

void __thiscall ss_SsEffectRenderEmitter_update(SsEffectRenderEmitter *self,float param_1)

{
  long lVar1;
  undefined8 uVar2;
  float fVar3;
  
  fVar3 = *(float *)(((unsigned char *)self) + 0x38);
  lVar1 = *(long *)(((unsigned char *)self) + 0x20);
  *(float *)(((unsigned char *)self) + 0x38) = fVar3 + param_1;
  *(float *)(((unsigned char *)self) + 0x3c) = *(float *)(((unsigned char *)self) + 0x34) - (fVar3 + param_1);
  *(float *)(((unsigned char *)self) + 0xcc) = *(float *)(((unsigned char *)self) + 0xcc) + param_1;
  if (lVar1 != 0) {
    uVar2 = *(undefined8 *)(lVar1 + 8);
    *(undefined4 *)(((unsigned char *)self) + 0x10) = *(undefined4 *)(lVar1 + 0x10);
    *(undefined8 *)(((unsigned char *)self) + 8) = uVar2;
    *(undefined4 *)(((unsigned char *)self) + 0x14) = *(undefined4 *)(lVar1 + 0x14);
    *(undefined8 *)(((unsigned char *)self) + 0x18) = *(undefined8 *)(lVar1 + 0x18);
    *(undefined4 *)(((unsigned char *)self) + 0x44) = *(undefined4 *)(lVar1 + 0x44);
  }
  SsEffectFunctionExecuter_updateEmmiter((SsEffectBehavior *)(*(long *)(((unsigned char *)self) + 0x28) + 0x38),self);
  if (*(undefined4 **)(((unsigned char *)self) + 0x108) != (undefined4 *)0x0) {
    **(undefined4 **)(((unsigned char *)self) + 0x108) = *(undefined4 *)(((unsigned char *)self) + 0x104);
    *(SsEffectRenderEmitter **)(*(long *)(((unsigned char *)self) + 0x108) + 8) = (SsEffectRenderEmitter *)(((unsigned char *)self) + 0x50);
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x108) + 0x18) = *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x28) + 0xe8)
    ;
  }
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderEmitter_update(0x30f40cUL, (void *)static_cast<void (*)(SsEffectRenderEmitter *, float)>(&ss_SsEffectRenderEmitter_update));
