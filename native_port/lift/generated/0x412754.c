#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clearEmitterList @ 0x412754

/* ss_SsEffectRenderV2_clearEmitterList() */

void __thiscall ss_SsEffectRenderV2_clearEmitterList(SsEffectRenderV2 *self)

{
  long *plVar1;
  long *plVar2;
  long *plVar3;
  long *plVar4;
  ulong uVar5;
  
  plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0x10));
  plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0x18));
  if (plVar3 != plVar1) {
    uVar5 = 0;
    plVar2 = (long *)*plVar1;
    plVar4 = (long *)(plVar3);
    while( true ) {
      plVar3 = (long *)(plVar1);
      if (plVar2 != (long *)0x0) {
        lift_icall((void *)(*plVar2 + 8), (void *)plVar2);
        plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0x10));
        plVar4 = (long *)(*(long **)(((unsigned char *)self) + 0x18));
      }
      uVar5 = uVar5 + 1;
      if ((ulong)((long)plVar4 - (long)plVar3 >> 3) <= uVar5) break;
      plVar2 = (long *)plVar3[uVar5];
      plVar1 = (long *)(plVar3);
    }
  }
  *(long **)(((unsigned char *)self) + 0x18) = plVar3;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = *(undefined8 *)(((unsigned char *)self) + 0x28);
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_clearEmitterList(0x312754UL, (void *)static_cast<void (*)(SsEffectRenderV2 *)>(&ss_SsEffectRenderV2_clearEmitterList));
