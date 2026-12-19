#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// networkConnectCheck @ 0x434adc

/* CMenuDLCProp_networkConnectCheck() */

undefined4 __thiscall CMenuDLCProp_networkConnectCheck(CMenuDLCProp *self)

{
  long lVar1;
  char *pcVar2;
  ulong uVar3;
  undefined4 uVar4;
  
  uVar4 = 1;
  switch(*(undefined4 *)(((unsigned char *)self) + 500)) {
  case 0:
    break;
  case 1:
    uVar4 = 2;
    break;
  case 2:
    lVar1 = (decltype(lVar1))fine_lib_Lib_ConnectProt_getInstance();
    if ((*(byte *)(lVar1 + 8) & 1) == 0) {
      pcVar2 = (char *)(lVar1 + 9);
    }
    else {
      pcVar2 = (char *)(*(char **)(lVar1 + 0x18));
    }
    uVar3 = (decltype(uVar3))fine_lib_Lib_DeviceSystem_isNetworkConnect(pcVar2);
    uVar4 = 3;
    if ((uVar3 & 1) != 0) {
      uVar4 = 4;
    }
    break;
  case 3:
    uVar4 = 7;
    break;
  case 4:
    uVar4 = 5;
    break;
  case 5:
    uVar4 = 6;
    break;
  case 6:
    uVar4 = 8;
    break;
  case 7:
    uVar4 = 0xb;
    break;
  case 8:
    uVar4 = 9;
    break;
  case 9:
    uVar4 = 10;
    break;
  case 10:
    return 1;
  case 0xb:
    return 0xffffffff;
  default:
    goto switchD_00434b10_caseD_a;
  }
  *(undefined4 *)(((unsigned char *)self) + 500) = uVar4;
  *(undefined4 *)(((unsigned char *)self) + 0x1f8) = 0;
switchD_00434b10_caseD_a:
  return 0;
}


static lift_fn_register lift_reg_CMenuDLCProp_networkConnectCheck(0x334adcUL, (void *)static_cast<undefined4 (*)(CMenuDLCProp *)>(&CMenuDLCProp_networkConnectCheck));
