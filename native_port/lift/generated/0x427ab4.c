#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsMakerLogoEnd @ 0x427ab4

/* CMenuManager_IsMakerLogoEnd() */

undefined8 __thiscall CMenuManager_IsMakerLogoEnd(CMenuManager *self)

{
  long lVar1;
  
  lVar1 = *(long *)(((unsigned char *)self) + 8);
  if ((lVar1 != 0) && ((*(float *)(lVar1 + 0x50) < 1.0 || (*(int *)(lVar1 + 0x5c) < 3)))) {
    return 0;
  }
  return 1;
}


static lift_fn_register lift_reg_CMenuManager_IsMakerLogoEnd(0x327ab4UL, (void *)static_cast<undefined8 (*)(CMenuManager *)>(&CMenuManager_IsMakerLogoEnd));
