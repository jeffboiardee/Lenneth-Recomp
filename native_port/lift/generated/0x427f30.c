#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsBattleWinScreenEnd @ 0x427f30

/* CMenuManager_IsBattleWinScreenEnd() */

void __thiscall CMenuManager_IsBattleWinScreenEnd(CMenuManager *self)

{
  if (*(CMenuBattleMain **)(((unsigned char *)self) + 0x10) == (CMenuBattleMain *)0x0) {
    CJoyPad_IsDecision();
    return;
  }
  CMenuBattleMain_IsBattleMenuEnd(*(CMenuBattleMain **)(((unsigned char *)self) + 0x10));
  return;
}


static lift_fn_register lift_reg_CMenuManager_IsBattleWinScreenEnd(0x327f30UL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_IsBattleWinScreenEnd));
