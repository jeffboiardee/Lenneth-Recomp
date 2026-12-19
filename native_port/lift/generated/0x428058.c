#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GetBattleManager @ 0x428058

/* CMenuManager_GetBattleManager() */

undefined8 __thiscall CMenuManager_GetBattleManager(CMenuManager *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 0x10);
}


static lift_fn_register lift_reg_CMenuManager_GetBattleManager(0x328058UL, (void *)static_cast<undefined8 (*)(CMenuManager *)>(&CMenuManager_GetBattleManager));
