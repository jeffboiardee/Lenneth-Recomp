#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// PlaySE @ 0x5c7348

/* CSoundDriver_PlaySE(unsigned int, signed char, unsigned short) */

undefined8 __thiscall
CSoundDriver_PlaySE(CSoundDriver *self,uint param_1,undefined8 param_3,uint param_4)

{
  uint uVar1;
  long lVar2;
  Lib_CRISoundManager *this_00;
  int iVar3;
  ulong uVar4;
  
  if (self == (CSoundDriver *)0x0) {
    return 0;
  }
  uVar1 = param_1 >> 0x18;
  uVar4 = (ulong)uVar1;
  if (uVar1 == 0) {
    if (0xce < param_1) {
      return 0;
    }
    this_00 = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
    iVar3 = 1;
  }
  else {
    if (4 < uVar1) {
      return 0;
    }
    switch(param_1 & 0xffffff) {
    case 0:
    case 0xc:
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      if (*(int *)(lVar2 + (uVar4 - 1) * 0x24 + 0x710) < 0) {
        return 0;
      }
      this_00 = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      param_1 = *(uint *)(lVar2 + (uVar4 - 1) * 0x24 + 0x710);
      break;
    default:
      goto switchD_005c7394_caseD_1;
    case 4:
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      if (*(int *)(lVar2 + (uVar4 - 1) * 0x24 + 0x714) < 0) {
        return 0;
      }
      this_00 = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      param_1 = *(uint *)(lVar2 + (uVar4 - 1) * 0x24 + 0x714);
      break;
    case 5:
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      if (*(int *)(lVar2 + (uVar4 - 1) * 0x24 + 0x718) < 0) {
        return 0;
      }
      this_00 = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      param_1 = *(uint *)(lVar2 + (uVar4 - 1) * 0x24 + 0x718);
      break;
    case 6:
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      if (*(int *)(lVar2 + (uVar4 - 1) * 0x24 + 0x71c) < 0) {
        return 0;
      }
      this_00 = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      param_1 = *(uint *)(lVar2 + (uVar4 - 1) * 0x24 + 0x71c);
      break;
    case 7:
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      if (*(int *)(lVar2 + (uVar4 - 1) * 0x24 + 0x720) < 0) {
        return 0;
      }
      this_00 = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      param_1 = *(uint *)(lVar2 + (uVar4 - 1) * 0x24 + 0x720);
      break;
    case 8:
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      if (*(int *)(lVar2 + (uVar4 - 1) * 0x24 + 0x724) < 0) {
        return 0;
      }
      this_00 = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      param_1 = *(uint *)(lVar2 + (uVar4 - 1) * 0x24 + 0x724);
      break;
    case 9:
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      if (*(int *)(lVar2 + (uVar4 - 1) * 0x24 + 0x728) < 0) {
        return 0;
      }
      this_00 = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      param_1 = *(uint *)(lVar2 + (uVar4 - 1) * 0x24 + 0x728);
      break;
    case 10:
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      if (*(int *)(lVar2 + (uVar4 - 1) * 0x24 + 0x72c) < 0) {
        return 0;
      }
      this_00 = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      param_1 = *(uint *)(lVar2 + (uVar4 - 1) * 0x24 + 0x72c);
      break;
    case 0xb:
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      if (*(int *)(lVar2 + (uVar4 - 1) * 0x24 + 0x730) < 0) {
        return 0;
      }
      this_00 = (Lib_CRISoundManager *)fine_lib_Lib_CRISoundManager_getInstance();
      lVar2 = (decltype(lVar2))fine_lib_Lib_CRISoundManager_getInstance();
      param_1 = *(uint *)(lVar2 + (uVar4 - 1) * 0x24 + 0x730);
    }
    iVar3 = 2;
  }
  fine_lib_Lib_CRISoundManager_set_reservation_sound_data(this_00,iVar3,param_1,param_4 & 0xffff);
switchD_005c7394_caseD_1:
  return 0;
}


static lift_fn_register lift_reg_CSoundDriver_PlaySE(0x4c7348UL, (void *)static_cast<undefined8 (*)(CSoundDriver *, uint, undefined8, uint)>(&CSoundDriver_PlaySE));
