#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ClearNextMainMenu @ 0x427814

/* CMenuManager_ClearNextMainMenu() */

void __thiscall CMenuManager_ClearNextMainMenu(CMenuManager *self)

{
  *(undefined4 *)(((unsigned char *)self) + 0x20) = 0xffffffff;
  return;
}


static lift_fn_register lift_reg_CMenuManager_ClearNextMainMenu(0x327814UL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_ClearNextMainMenu));
