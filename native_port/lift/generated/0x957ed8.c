#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00957ed8 @ 0x957ed8

void FUN_00957ed8(ulong param_1,undefined1 *param_2,long param_3) LIFT_C_LABEL("FUN_00957ed8");
void FUN_00957ed8(ulong param_1,undefined1 *param_2,long param_3)

{
  uint uVar1;
  char cVar2;
  long lVar3;
  int iVar4;
  ulong uVar5;
  int iVar6;
  long lVar7;
  
  uVar5 = param_1 >> 0x18 & 0xff;
  iVar4 = (int)uVar5;
  if ((iVar4 - 0x5bU < 6) || (0x39 < iVar4 - 0x41U)) {
    *param_2 = 0x5b;
    iVar4 = 4;
    cVar2 = "0123456789ABCDEF0123456789ABCDEF"[uVar5 >> 4];
    param_2[2] = "0123456789ABCDEF0123456789ABCDEF"[param_1 >> 0x18 & 0xf];
    param_2[1] = cVar2;
    param_2[3] = 0x5d;
  }
  else {
    *param_2 = (char)(param_1 >> 0x18);
    iVar4 = 1;
  }
  uVar5 = param_1 >> 0x10 & 0xffff;
  uVar1 = (uint)uVar5 & 0xff;
  if ((uVar1 - 0x5b < 6) || (0x39 < uVar1 - 0x41)) {
    cVar2 = "0123456789ABCDEF0123456789ABCDEF"[uVar5 >> 4 & 0xf];
    param_2[iVar4] = 0x5b;
    iVar6 = iVar4 + 4;
    param_2[iVar4 + 1] = cVar2;
    param_2[iVar4 + 2] = "0123456789ABCDEF0123456789ABCDEF"[param_1 >> 0x10 & 0xf];
    param_2[iVar4 + 3] = 0x5d;
  }
  else {
    iVar6 = iVar4 + 1;
    param_2[iVar4] = (char)uVar5;
  }
  uVar5 = param_1 >> 8 & 0xffffff;
  uVar1 = (uint)uVar5 & 0xff;
  if ((uVar1 - 0x5b < 6) || (0x39 < uVar1 - 0x41)) {
    cVar2 = "0123456789ABCDEF0123456789ABCDEF"[uVar5 >> 4 & 0xf];
    param_2[iVar6] = 0x5b;
    iVar4 = iVar6 + 4;
    param_2[iVar6 + 1] = cVar2;
    param_2[iVar6 + 2] = "0123456789ABCDEF0123456789ABCDEF"[param_1 >> 8 & 0xf];
    param_2[iVar6 + 3] = 0x5d;
  }
  else {
    iVar4 = iVar6 + 1;
    param_2[iVar6] = (char)uVar5;
  }
  uVar1 = (uint)param_1 & 0xff;
  if ((uVar1 - 0x5b < 6) || (0x39 < uVar1 - 0x41)) {
    param_2[iVar4] = 0x5b;
    param_2[iVar4 + 1] = "0123456789ABCDEF0123456789ABCDEF"[param_1 >> 4 & 0xf];
    iVar6 = iVar4 + 4;
    param_2[iVar4 + 2] = "0123456789ABCDEF0123456789ABCDEF"[param_1 & 0xf];
    param_2[iVar4 + 3] = 0x5d;
  }
  else {
    param_2[iVar4] = (char)param_1;
    iVar6 = iVar4 + 1;
  }
  if (param_3 == 0) {
    param_2[iVar6] = 0;
    return;
  }
  iVar4 = iVar6 + 2;
  param_2[iVar6] = 0x3a;
  lVar7 = (long)iVar4;
  param_2[iVar6 + 1] = 0x20;
  lVar3 = 0;
  do {
    if (*(char *)(param_3 + lVar3) == '\0') break;
    iVar4 = iVar4 + 1;
    param_2[lVar3 + lVar7] = *(char *)(param_3 + lVar3);
    lVar3 = lVar3 + 1;
  } while (iVar4 != iVar6 + 0xc5);
  param_2[iVar4] = 0;
  return;
}


static lift_fn_register lift_reg_FUN_00957ed8(0x857ed8UL, (void *)static_cast<void (*)(ulong, undefined1 *, long)>(&FUN_00957ed8));
