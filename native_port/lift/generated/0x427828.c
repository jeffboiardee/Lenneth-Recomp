#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetNextMainMenu @ 0x427828

/* CMenuManager_SetNextMainMenu(CMenuManager::EMainMenuReturnID) */

void __thiscall CMenuManager_SetNextMainMenu(CMenuManager *self,undefined4 param_2)

{
  *(undefined4 *)(((unsigned char *)self) + 0x20) = param_2;
  return;
}


static lift_fn_register lift_reg_CMenuManager_SetNextMainMenu(0x327828UL, (void *)static_cast<void (*)(CMenuManager *, undefined4)>(&CMenuManager_SetNextMainMenu));
