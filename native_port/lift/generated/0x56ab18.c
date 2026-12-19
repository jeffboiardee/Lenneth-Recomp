#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GetControllData @ 0x56ab18

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* GetControllData() */

void GetControllData(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar3 = (decltype(uVar3))xpLibpad_GetPadStockStatus(0);
  puVar2 = (decltype(puVar2))lift_load(&PTR_Ctrl1_00bc5eb0, 0, 8);
  *(undefined2 *)lift_load(&PTR_Ctrl1_00bc5eb0, 0, 8) = uVar3;
  uVar3 = (decltype(uVar3))xpLibpad_GetPadStockStatus(1);
  puVar1 = (decltype(puVar1))lift_load(&PTR_Ctrl2_00bc5258, 0, 8);
  *(undefined2 *)lift_load(&PTR_Ctrl2_00bc5258, 0, 8) = uVar3;
  uVar3 = (decltype(uVar3))xpLibpad_GetPadSingleStatus(0);
  *(undefined2 *)(puVar2 + 2) = uVar3;
  uVar3 = (decltype(uVar3))xpLibpad_GetPadSingleStatus(1);
  *(undefined2 *)(puVar1 + 2) = uVar3;
  uVar3 = (decltype(uVar3))xpLibpad_GetPadRepeatStatus(0);
  *(undefined2 *)(puVar2 + 4) = uVar3;
  uVar3 = (decltype(uVar3))xpLibpad_GetPadRepeatStatus(1);
  *(undefined2 *)(puVar1 + 4) = uVar3;
  uVar4 = (decltype(uVar4))xpLibpad_GetAnalogPosition(0,(int *)(puVar2 + 8),(int *)(puVar2 + 0xc),(int *)(puVar2 + 0x10),
                     (int *)(puVar2 + 0x14));
  *(ushort *)(puVar2 + 6) = uVar4 & 1;
  uVar4 = (decltype(uVar4))xpLibpad_GetAnalogPosition(1,(int *)(puVar1 + 8),(int *)(puVar1 + 0xc),(int *)(puVar1 + 0x10),
                     (int *)(puVar1 + 0x14));
  *(ushort *)(puVar1 + 6) = uVar4 & 1;
  xpLibpad_SetReadPad(0);
  xpLibpad_SetReadPad(1);
  return;
}


static lift_fn_register lift_reg_GetControllData(0x46ab18UL, (void *)static_cast<void (*)()>(&GetControllData));
