#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GetNextMainMenu @ 0x427820

/* CMenuManager_GetNextMainMenu() */

undefined4 __thiscall CMenuManager_GetNextMainMenu(CMenuManager *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x20);
}


static lift_fn_register lift_reg_CMenuManager_GetNextMainMenu(0x327820UL, (void *)static_cast<undefined4 (*)(CMenuManager *)>(&CMenuManager_GetNextMainMenu));
