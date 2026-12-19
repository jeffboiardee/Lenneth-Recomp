#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Initialize @ 0x40f294

/* ss_SsEffectRenderEmitter_Initialize() */

void __thiscall ss_SsEffectRenderEmitter_Initialize(SsEffectRenderEmitter *self)

{
  long lVar1;
  
  if (((unsigned char *)self)[0x31] == (unsigned char)0x0) {
    for (lVar1 = *(long *)(*(long *)(((unsigned char *)self) + 0x28) + 0x10); lVar1 != 0;
        lVar1 = *(long *)(lVar1 + 0x20)) {
      if (*(int *)(lVar1 + 0x30) == 2) {
        *(long *)(((unsigned char *)self) + 0xb0) = lVar1;
      }
    }
    SsEffectFunctionExecuter_initalize((SsEffectBehavior *)(*(long *)(((unsigned char *)self) + 0x28) + 0x38),self);
    *(undefined4 *)(((unsigned char *)self) + 0xcc) = *(undefined4 *)(((unsigned char *)self) + 200);
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x31) = 0x1;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderEmitter_Initialize(0x30f294UL, (void *)static_cast<void (*)(SsEffectRenderEmitter *)>(&ss_SsEffectRenderEmitter_Initialize));
