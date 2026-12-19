#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsAutoBattle @ 0x451ed8

/* CMenuBattleMain_IsAutoBattle() */

unsigned long __thiscall CMenuBattleMain_IsAutoBattle(CMenuBattleMain *self)

{
  return ((unsigned char *)self)[0x1c8];
}


static lift_fn_register lift_reg_CMenuBattleMain_IsAutoBattle(0x351ed8UL, (void *)static_cast<unsigned long (*)(CMenuBattleMain *)>(&CMenuBattleMain_IsAutoBattle));
