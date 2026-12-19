#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x4127d8

/* ss_SsEffectRenderV2_update() */

void __thiscall ss_SsEffectRenderV2_update(SsEffectRenderV2 *self)

{
  ulong uVar1;
  int iVar2;
  float fVar3;
  
  if ((((((unsigned char *)self)[0x81] != (unsigned char)0x0) &&
       (*(undefined4 *)(((unsigned char *)self) + 0x5c) = *(undefined4 *)(((unsigned char *)self) + 0x58),
       ((unsigned char *)self)[0x70] == (unsigned char)0x0)) &&
      (uVar1 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x40), self), (uVar1 & 1) != 0)) &&
     (fVar3 = *(float *)(((unsigned char *)self) + 0x58), uVar1 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x80), self),
     lift_f32lo((uint64_t)(uVar1)) < fVar3)) {
    fVar3 = *(float *)(((unsigned char *)self) + 0x58);
    uVar1 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x80), self);
    iVar2 = 0;
    if (uVar1 != 0) {
      iVar2 = (int)((ulong)(long)(int)fVar3 / uVar1);
    }
    *(float *)(((unsigned char *)self) + 0x5c) = (float)((int)fVar3 - iVar2 * (int)uVar1);
    fVar3 = *(float *)(((unsigned char *)self) + 0x58);
    uVar1 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x80), self);
    iVar2 = (int)(fVar3 / lift_f32lo((uint64_t)(uVar1)));
    if (*(char *)(*(long *)(((unsigned char *)self) + 8) + 0x2c) != '\0') {
      iVar2 = 0;
    }
    *(int *)(((unsigned char *)self) + 0x84) = iVar2;
  }
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_update(0x3127d8UL, (void *)static_cast<void (*)(SsEffectRenderV2 *)>(&ss_SsEffectRenderV2_update));
