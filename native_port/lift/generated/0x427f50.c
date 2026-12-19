#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CloseSpecialSelecter @ 0x427f50

/* CMenuManager_CloseSpecialSelecter() */

void __thiscall CMenuManager_CloseSpecialSelecter(CMenuManager *self)

{
  if (*(CMenuBattleMain **)(((unsigned char *)self) + 0x10) == (CMenuBattleMain *)0x0) {
    return;
  }
  CMenuBattleMain_CloseSpecialSelecter(*(CMenuBattleMain **)(((unsigned char *)self) + 0x10));
  return;
}


static lift_fn_register lift_reg_CMenuManager_CloseSpecialSelecter(0x327f50UL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_CloseSpecialSelecter));
