#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// InitInstance @ 0x6e7d44

/* Title_CValkyrieTitleApp_InitInstance() */

void Title_CValkyrieTitleApp_InitInstance(void)

{
  undefined8 uVar1;
  undefined *puVar2;
  undefined *puVar3;
  byte bVar4;
  long lVar5;
  CCommonMemory *self;
  
  CPSApp_InitInstance();
  lVar5 = (decltype(lVar5))AfxGetBios();
  puVar3 = (decltype(puVar3))lift_load(&PTR_pBiosU_00bc5480, 0, 8);
  *(long *)lift_load(&PTR_pCD_00bc0f30, 0, 8) = lVar5 + 0x10;
  *(long *)lift_load(&PTR_pSound_00bc5c48, 0, 8) = lVar5 + 0xa0;
  *(long *)lift_load(&PTR_pDecompress_00bbfda8, 0, 8) = lVar5 + 8;
  puVar2 = (decltype(puVar2))lift_load(&PTR_pSDecomp_00bc1710, 0, 8);
  *(long *)puVar3 = lVar5;
  self = (CCommonMemory *)(lVar5 + 0x28);
  *(long *)puVar2 = lVar5 + 9;
  bVar4 = (decltype(bVar4))lift_load(&DAT_00d539d0, 0, 8);
  puVar2 = (decltype(puVar2))lift_load(&PTR_pCM_00bc1c60, 0, 8);
  *(CCommonMemory **)lift_load(&PTR_pCM_00bc1c60, 0, 8) = self;
  if ((bVar4 & 1) == 0) {
    DAT_00d539d0 = 1;
    xpLibpad_InitPad();
    lVar5 = (decltype(lVar5))CCommonMemory_comMemData(*(CCommonMemory **)puVar2);
    *(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) = lVar5;
    *(undefined2 *)(lVar5 + 0x170) = 0x4040;
    *(undefined4 *)(lVar5 + 0x5ec) = 0x7f7f4040;
    uVar1 = (decltype(uVar1))lift_load(&DAT_00a029c8, 0, 8);
    *(undefined1 *)(lVar5 + 0x172) = 0x40;
    *(undefined1 *)(lVar5 + 0x5f0) = 1;
    *(undefined1 *)(lVar5 + 0x5e9) = 2;
    *(undefined4 *)(lVar5 + 0x510) = 0x10002;
    *(undefined8 *)(lVar5 + 0x508) = uVar1;
    *(undefined2 *)(lVar5 + 0x514) = 2;
    self = (CCommonMemory *)(*(CCommonMemory **)puVar2);
  }
  CCommonMemory_clearScenarioBuffer(self);
  return;
}


static lift_fn_register lift_reg_Title_CValkyrieTitleApp_InitInstance(0x5e7d44UL, (void *)static_cast<void (*)()>(&Title_CValkyrieTitleApp_InitInstance));
