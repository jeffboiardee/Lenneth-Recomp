#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SsEffectRenderV2 @ 0x412fe8

/* ss_SsEffectRenderV2_dtor() */

void __thiscall ss_SsEffectRenderV2_dtor__0x412fe8(SsEffectRenderV2 *self)

{
  long *plVar1;
  long *plVar2;
  long *plVar3;
  void *pvVar4;
  long *plVar5;
  long *plVar6;
  ulong uVar7;
  
  plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x10));
  plVar5 = (long *)(*(long **)(((unsigned char *)self) + 0x18));
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc1378) + 0x10;
  if (plVar5 != plVar2) {
    uVar7 = 0;
    plVar3 = (long *)*plVar2;
    plVar1 = (long *)(plVar2);
    plVar6 = (long *)(plVar5);
    while( true ) {
      plVar5 = (long *)(plVar1);
      if (plVar3 != (long *)0x0) {
        lift_icall((void *)(*plVar3 + 8), plVar3);
        plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x10));
        plVar6 = (long *)(*(long **)(((unsigned char *)self) + 0x18));
        plVar5 = (long *)(plVar2);
      }
      uVar7 = uVar7 + 1;
      if ((ulong)((long)plVar6 - (long)plVar5 >> 3) <= uVar7) break;
      plVar3 = (long *)plVar5[uVar7];
      plVar1 = (long *)(plVar5);
    }
  }
  pvVar4 = *(void **)(((unsigned char *)self) + 0x28);
  *(long **)(((unsigned char *)self) + 0x18) = plVar5;
  *(void **)(((unsigned char *)self) + 0x30) = pvVar4;
  if (pvVar4 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0x30) = pvVar4;
    lift_delete(pvVar4);
    plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x10));
  }
  if (plVar2 != (long *)0x0) {
    *(long **)(((unsigned char *)self) + 0x18) = plVar2;
    lift_delete(plVar2);
  }
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_dtor__0x412fe8(0x312fe8UL, (void *)static_cast<void (*)(SsEffectRenderV2 *)>(&ss_SsEffectRenderV2_dtor__0x412fe8));
