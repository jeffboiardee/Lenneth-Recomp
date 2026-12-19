#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsAutoBattle @ 0x427f20

/* CMenuManager_IsAutoBattle() */

void __thiscall CMenuManager_IsAutoBattle(CMenuManager *self)

{
  if (*(CMenuBattleMain **)(((unsigned char *)self) + 0x10) == (CMenuBattleMain *)0x0) {
    return;
  }
  CMenuBattleMain_IsAutoBattle(*(CMenuBattleMain **)(((unsigned char *)self) + 0x10));
  return;
}


static lift_fn_register lift_reg_CMenuManager_IsAutoBattle(0x327f20UL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_IsAutoBattle));
