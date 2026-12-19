#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsChanceTime @ 0x451e3c

/* CMenuBattleMain_IsChanceTime() */

unsigned long __thiscall CMenuBattleMain_IsChanceTime(CMenuBattleMain *self)

{
  return ((unsigned char *)self)[0x1d0];
}


static lift_fn_register lift_reg_CMenuBattleMain_IsChanceTime(0x351e3cUL, (void *)static_cast<unsigned long (*)(CMenuBattleMain *)>(&CMenuBattleMain_IsChanceTime));
