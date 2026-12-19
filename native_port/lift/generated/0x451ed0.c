#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsBattleMenuEnd @ 0x451ed0

/* CMenuBattleMain_IsBattleMenuEnd() */

unsigned long __thiscall CMenuBattleMain_IsBattleMenuEnd(CMenuBattleMain *self)

{
  return ((unsigned char *)self)[0x1f0];
}


static lift_fn_register lift_reg_CMenuBattleMain_IsBattleMenuEnd(0x351ed0UL, (void *)static_cast<unsigned long (*)(CMenuBattleMain *)>(&CMenuBattleMain_IsBattleMenuEnd));
