#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// actionDrawLicense @ 0x43b598

/* CMenuOptionLicense_actionDrawLicense(ACTIONDATA*) */

void CMenuOptionLicense_actionDrawLicense(ACTIONDATA *param_1)

{
  long lVar1;
  CMenuOptionLicense *self;
  int iVar2;
  float fVar3;
  
  if (((*(unsigned char *)lift_load(&PTR_s_alive_00bc3360, 0, 8)) != '\0') &&
     (self = *(CMenuOptionLicense **)(((unsigned char *)param_1) + 0x10), self != (CMenuOptionLicense *)0x0)) {
    fVar3 = *(float *)(((unsigned char *)self) + 0x50);
    lVar1 = *(long *)(((unsigned char *)self) + (long)*(int *)lift_load(&PTR_obi_00bc06b8, 0, 8) * 8 + 0xa8);
    iVar2 = (int)((1.0 - fVar3) * 255.0);
    *(long *)(((unsigned char *)self) + 0xb8) = lVar1;
    *(ulong *)(((unsigned char *)self) + 0xc0) = lVar1 + (ulong)*(uint *)(((unsigned char *)self) + 200);
    if (iVar2 != 0) {
      CMenuOptionLicense_drawTexts(self,iVar2);
    }
    if (*(ScrollModule **)(((unsigned char *)self) + 0x80) != (ScrollModule *)0x0) {
      ScrollModule_setScrollBarAlpha(*(ScrollModule **)(((unsigned char *)self) + 0x80),1.0 - fVar3);
    }
    *(int *)(((unsigned char *)self) + 0xec) = iVar2;
  }
  return;
}


static lift_fn_register lift_reg_CMenuOptionLicense_actionDrawLicense(0x33b598UL, (void *)static_cast<void (*)(ACTIONDATA *)>(&CMenuOptionLicense_actionDrawLicense));
