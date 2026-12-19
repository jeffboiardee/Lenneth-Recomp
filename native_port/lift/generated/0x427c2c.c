#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// OpenBattleWinMenu @ 0x427c2c

/* CMenuManager_OpenBattleWinMenu() */

void __thiscall CMenuManager_OpenBattleWinMenu(CMenuManager *self)

{
  if (*(CMenuBattleMain **)(((unsigned char *)self) + 0x10) == (CMenuBattleMain *)0x0) {
    return;
  }
  CMenuBattleMain_OpenWinMenu(*(CMenuBattleMain **)(((unsigned char *)self) + 0x10));
  return;
}


static lift_fn_register lift_reg_CMenuManager_OpenBattleWinMenu(0x327c2cUL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_OpenBattleWinMenu));
