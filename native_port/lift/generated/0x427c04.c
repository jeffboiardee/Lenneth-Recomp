#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// UpdateBattleCommand @ 0x427c04

/* CMenuManager_UpdateBattleCommand(unsigned short*, unsigned short*, unsigned short*) */

undefined8 __thiscall
CMenuManager_UpdateBattleCommand(CMenuManager *self,ushort *param_1,ushort *param_2,ushort *param_3)

{
  *param_1 = 0;
  *param_2 = 0;
  *param_3 = 0;
  return 0;
}


static lift_fn_register lift_reg_CMenuManager_UpdateBattleCommand(0x327c04UL, (void *)static_cast<undefined8 (*)(CMenuManager *, ushort *, ushort *, ushort *)>(&CMenuManager_UpdateBattleCommand));
