#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsAttackCommand @ 0x451ba0

/* CMenuBattleMain_IsAttackCommand(int) */

undefined8 __thiscall CMenuBattleMain_IsAttackCommand(CMenuBattleMain *self,int param_1)

{
  undefined8 uVar1;
  ulong uVar2;
  
  if (((unsigned char *)self)[0x204] != (unsigned char)0x0) {
    if (((unsigned char *)self)[0x1c8] != (unsigned char)0x0) {
      uVar1 = (decltype(uVar1))CMenuBattleMain_getAutoBattleLogic(self,param_1);
      return uVar1;
    }
    switch(param_1) {
    case 0:
      if ((((unsigned char *)self)[0x1d4] & 0x44) != 0) {
        return 1;
      }
      uVar2 = (decltype(uVar2))CJoyPad_IsPush(7);
      break;
    case 1:
      if ((((unsigned char *)self)[0x1d4] & 0x22) != 0) {
        return 1;
      }
      uVar2 = (decltype(uVar2))CJoyPad_IsPush(6);
      break;
    case 2:
      if ((((unsigned char *)self)[0x1d4] & 0x11) != 0) {
        return 1;
      }
      uVar2 = (decltype(uVar2))CJoyPad_IsPush(4);
      break;
    case 3:
      if ((((unsigned char *)self)[0x1d4] & 0x88) != 0) {
        return 1;
      }
      uVar2 = (decltype(uVar2))CJoyPad_IsPush(5);
      break;
    default:
      goto switchD_00451be0_default;
    }
    if ((uVar2 & 1) != 0) {
      return 1;
    }
  }
switchD_00451be0_default:
  return 0;
}


static lift_fn_register lift_reg_CMenuBattleMain_IsAttackCommand(0x351ba0UL, (void *)static_cast<undefined8 (*)(CMenuBattleMain *, int)>(&CMenuBattleMain_IsAttackCommand));
