#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CloseBattleMenu @ 0x427c18

/* CMenuManager_CloseBattleMenu() */

void __thiscall CMenuManager_CloseBattleMenu(CMenuManager *self)

{
  if (*(long *)(((unsigned char *)self) + 0x10) != 0) {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x10) + 0x6c) = 1;
  }
  return;
}


static lift_fn_register lift_reg_CMenuManager_CloseBattleMenu(0x327c18UL, (void *)static_cast<void (*)(CMenuManager *)>(&CMenuManager_CloseBattleMenu));
