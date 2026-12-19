#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsChanceTime @ 0x427f60

/* CMenuManager_IsChanceTime() */

void __thiscall CMenuManager_IsChanceTime(CMenuManager *self)

{
  if (*(CMenuBattleMain **)(((unsigned char *)self) + 0x10) == (CMenuBattleMain *)0x0) {
    return;
  }
  CMenuBattleMain_IsChanceTime(*(CMenuBattleMain **)(((unsigned char *)self) + 0x10));
  return;
}


static lift_fn_register lift_reg_CMenuManager_IsChanceTime(0x327f60UL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_IsChanceTime));
