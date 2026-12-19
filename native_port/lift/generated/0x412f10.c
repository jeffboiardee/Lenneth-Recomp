#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getCurrentFPS @ 0x412f10

/* ss_SsEffectRenderV2_getCurrentFPS() */

int __thiscall ss_SsEffectRenderV2_getCurrentFPS(SsEffectRenderV2 *self)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x1e;
  if (*(long *)(((unsigned char *)self) + 8) != 0) {
    iVar1 = *(int *)(*(long *)(((unsigned char *)self) + 8) + 0x30);
    iVar2 = 0x1e;
    if (iVar1 != 0) {
      iVar2 = iVar1;
    }
  }
  return iVar2;
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_getCurrentFPS(0x312f10UL, (void *)static_cast<int (*)(SsEffectRenderV2 *)>(&ss_SsEffectRenderV2_getCurrentFPS));
