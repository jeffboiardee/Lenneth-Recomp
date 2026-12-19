#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clearItemList @ 0x4347b0

/* CMenuDLCProp_clearItemList() */

void __thiscall CMenuDLCProp_clearItemList(CMenuDLCProp *self)

{
  long lVar1;
  long lVar2;
  
  lVar1 = 0;
  do {
    lVar2 = *(long *)(((unsigned char *)self) + lVar1 + 0x150);
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(lVar2 + 0x70),false);
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(lVar2 + 0x78),false);
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(lVar2 + 0x80),false);
    lVar1 = lVar1 + 8;
  } while (lVar1 != 0x50);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x88) + 5) = 0;
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x90) + 5) = 0;
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x98) + 5) = 0;
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0,false);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0,false);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),0,false);
  return;
}


static lift_fn_register lift_reg_CMenuDLCProp_clearItemList(0x3347b0UL, (void *)static_cast<void (*)(CMenuDLCProp *)>(&CMenuDLCProp_clearItemList));
