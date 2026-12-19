#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// OpenSpecialSelecter @ 0x427f40

/* CMenuManager_OpenSpecialSelecter() */

void __thiscall CMenuManager_OpenSpecialSelecter(CMenuManager *self)

{
  if (*(CMenuBattleMain **)(((unsigned char *)self) + 0x10) == (CMenuBattleMain *)0x0) {
    return;
  }
  CMenuBattleMain_OpenSpecialSelecter(*(CMenuBattleMain **)(((unsigned char *)self) + 0x10));
  return;
}


static lift_fn_register lift_reg_CMenuManager_OpenSpecialSelecter(0x327f40UL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_OpenSpecialSelecter));
