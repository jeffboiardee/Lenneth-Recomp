#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Draw @ 0x43485c

/* CMenuDLCProp_Draw() */

void __thiscall CMenuDLCProp_Draw(CMenuDLCProp *self)

{
  float fVar1;
  float fVar2;
  
  if (*(long **)(((unsigned char *)self) + 0x68) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x68) + 0x20), *(long **)(((unsigned char *)self) + 0x68));
    CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),0.0);
    CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),0.0);
    CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),0.0);
    CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0.0);
    CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0.0);
    CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),0.0);
    CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0.0);
    CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),0.0);
    CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),0.0);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x150) + 0x20), *(long **)(((unsigned char *)self) + 0x150));
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x158) + 0x20), *(long **)(((unsigned char *)self) + 0x158));
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x160) + 0x20), *(long **)(((unsigned char *)self) + 0x160));
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x168) + 0x20), *(long **)(((unsigned char *)self) + 0x168));
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x170) + 0x20), *(long **)(((unsigned char *)self) + 0x170));
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x178) + 0x20), *(long **)(((unsigned char *)self) + 0x178));
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x180) + 0x20), *(long **)(((unsigned char *)self) + 0x180));
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x188) + 0x20), *(long **)(((unsigned char *)self) + 0x188));
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 400) + 0x20), *(long **)(((unsigned char *)self) + 400));
                    /* WARNING: Could not recover jumptable at 0x00434998. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x198) + 0x20), *(long **)(((unsigned char *)self) + 0x198));
    return;
  }
  fVar2 = *(float *)(((unsigned char *)self) + 0x50);
  *(float *)(((unsigned char *)self) + 0x1ec) = fVar2;
  fVar1 = 1.0;
  if ((fVar2 <= 1.0) && (fVar1 = 0.0, 0.0 <= fVar2)) {
    fVar1 = fVar2;
  }
  *(float *)(((unsigned char *)self) + 0x1ec) = fVar1;
  CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),fVar1);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x150) + 0x20), *(long **)(((unsigned char *)self) + 0x150));
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x158) + 0x20), *(long **)(((unsigned char *)self) + 0x158));
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x160) + 0x20), *(long **)(((unsigned char *)self) + 0x160));
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x168) + 0x20), *(long **)(((unsigned char *)self) + 0x168));
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x170) + 0x20), *(long **)(((unsigned char *)self) + 0x170));
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x178) + 0x20), *(long **)(((unsigned char *)self) + 0x178));
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x180) + 0x20), *(long **)(((unsigned char *)self) + 0x180));
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x188) + 0x20), *(long **)(((unsigned char *)self) + 0x188));
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 400) + 0x20), *(long **)(((unsigned char *)self) + 400));
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x198) + 0x20), *(long **)(((unsigned char *)self) + 0x198));
  CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),1.0);
  CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),1.0);
  CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),1.0);
  CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),1.0);
  CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),1.0);
  CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),1.0);
  CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),1.0);
  CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),1.0);
  return;
}


static lift_fn_register lift_reg_CMenuDLCProp_Draw(0x33485cUL, (void *)static_cast<void (*)(CMenuDLCProp *)>(&CMenuDLCProp_Draw));
