#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsCloseCampMenu @ 0x428010

/* CMenuManager_IsCloseCampMenu() */

undefined8 __thiscall CMenuManager_IsCloseCampMenu(CMenuManager *self)

{
  long lVar1;
  
  lVar1 = *(long *)(((unsigned char *)self) + 0x18);
  if ((lVar1 != 0) && ((*(float *)(lVar1 + 0x50) < 1.0 || (*(int *)(lVar1 + 0x5c) < 3)))) {
    return 0;
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x34) = 0x0;
  return 1;
}


static lift_fn_register lift_reg_CMenuManager_IsCloseCampMenu(0x328010UL, (void *)static_cast<undefined8 (*)(CMenuManager *)>(&CMenuManager_IsCloseCampMenu));
