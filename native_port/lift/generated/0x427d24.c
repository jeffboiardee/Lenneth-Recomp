#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsChanceTimeCancelCommand @ 0x427d24

/* CMenuManager_IsChanceTimeCancelCommand() */

undefined8 __thiscall CMenuManager_IsChanceTimeCancelCommand(CMenuManager *self)

{
  ulong uVar1;
  undefined8 uVar2;
  
  uVar1 = (decltype(uVar1))CJoyPad_IsRepeat(0);
  if (((uVar1 & 1) == 0) && (uVar1 = (decltype(uVar1))CJoyPad_IsRepeat(2), (uVar1 & 1) == 0)) {
    uVar2 = 0;
    if (*(CMenuBattleMain **)(((unsigned char *)self) + 0x10) != (CMenuBattleMain *)0x0) {
      uVar2 = (decltype(uVar2))CMenuBattleMain_IsCancelChanceTime(*(CMenuBattleMain **)(((unsigned char *)self) + 0x10));
      return uVar2;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}


static lift_fn_register lift_reg_CMenuManager_IsChanceTimeCancelCommand(0x327d24UL, (void *)static_cast<undefined8 (*)(CMenuManager *)>(&CMenuManager_IsChanceTimeCancelCommand));
