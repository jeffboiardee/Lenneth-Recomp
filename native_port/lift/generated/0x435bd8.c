#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getItemInfo @ 0x435bd8

/* CMenuDLC_getItemInfo() */

void __thiscall CMenuDLC_getItemInfo(CMenuDLC *self)

{
  int iVar1;
  undefined *puVar2;
  undefined *puVar3;
  uint uVar4;
  ulong uVar5;
  CVPDataBase *pCVar6;
  long lVar7;
  
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  puVar2 = (decltype(puVar2))lift_load(&PTR_ShopTblDLC_00bc00f8, 0, 8);
  lVar7 = 0;
  do {
    pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar3);
    iVar1 = *(int *)(puVar2 + lVar7);
    if (pCVar6 == (CVPDataBase *)0x0) {
      pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00435c48 to 00435c4b has its CatchHandler @ 00435dbc */
      CVPDataBase_CVPDataBase(pCVar6);
      *(CVPDataBase **)puVar3 = pCVar6;
    }
    uVar5 = (decltype(uVar5))CVPDataBase_IsDLCBuy(pCVar6,iVar1);
    if ((uVar5 & 1) != 0) {
      switch(iVar1) {
      case 1:
        *(undefined4 *)(((unsigned char *)self) + 0x108) = 1;
        break;
      case 2:
        *(undefined4 *)(((unsigned char *)self) + 0x130) = 1;
        break;
      case 3:
        *(undefined4 *)(((unsigned char *)self) + 0x158) = 1;
        break;
      case 4:
        *(undefined4 *)(((unsigned char *)self) + 0x180) = 1;
        break;
      case 6:
        *(undefined4 *)(((unsigned char *)self) + 0x108) = 1;
        *(undefined4 *)(((unsigned char *)self) + 0x130) = 1;
        break;
      case 7:
        *(undefined4 *)(((unsigned char *)self) + 0x158) = 1;
        *(undefined4 *)(((unsigned char *)self) + 0x180) = 1;
      case 5:
        *(undefined4 *)(((unsigned char *)self) + 0x1a8) = 1;
      }
    }
    lVar7 = lVar7 + 0x98;
  } while (lVar7 != 0x5f0);
  pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar3);
  if (pCVar6 == (CVPDataBase *)0x0) {
    pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00435cbc to 00435cbf has its CatchHandler @ 00435db0 */
    CVPDataBase_CVPDataBase(pCVar6);
    *(CVPDataBase **)puVar3 = pCVar6;
  }
  uVar4 = (decltype(uVar4))CVPDataBase_IsCheatEnable((undefined8)(uintptr_t)pCVar6,1);
  *(uint *)(((unsigned char *)self) + 0x10c) = uVar4 & 1;
  pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar3);
  if (pCVar6 == (CVPDataBase *)0x0) {
    pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00435cec to 00435cef has its CatchHandler @ 00435db0 */
    CVPDataBase_CVPDataBase(pCVar6);
    *(CVPDataBase **)puVar3 = pCVar6;
  }
  uVar4 = (decltype(uVar4))CVPDataBase_IsCheatEnable((undefined8)(uintptr_t)pCVar6,2);
  *(uint *)(((unsigned char *)self) + 0x134) = uVar4 & 1;
  pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar3);
  if (pCVar6 == (CVPDataBase *)0x0) {
    pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00435d1c to 00435d1f has its CatchHandler @ 00435db0 */
    CVPDataBase_CVPDataBase(pCVar6);
    *(CVPDataBase **)puVar3 = pCVar6;
  }
  uVar4 = (decltype(uVar4))CVPDataBase_IsCheatEnable((undefined8)(uintptr_t)pCVar6,4);
  *(uint *)(((unsigned char *)self) + 0x15c) = uVar4 & 1;
  pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar3);
  if (pCVar6 == (CVPDataBase *)0x0) {
    pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00435d4c to 00435d4f has its CatchHandler @ 00435db0 */
    CVPDataBase_CVPDataBase(pCVar6);
    *(CVPDataBase **)puVar3 = pCVar6;
  }
  uVar4 = (decltype(uVar4))CVPDataBase_IsCheatEnable((undefined8)(uintptr_t)pCVar6,8);
  *(uint *)(((unsigned char *)self) + 0x184) = uVar4 & 1;
  pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar3);
  if (pCVar6 == (CVPDataBase *)0x0) {
    pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00435d7c to 00435d7f has its CatchHandler @ 00435db0 */
    CVPDataBase_CVPDataBase(pCVar6);
    *(CVPDataBase **)puVar3 = pCVar6;
  }
  uVar4 = (decltype(uVar4))CVPDataBase_IsCheatEnable((undefined8)(uintptr_t)pCVar6,0x10);
  *(uint *)(((unsigned char *)self) + 0x1ac) = uVar4 & 1;
  return;
}


static lift_fn_register lift_reg_CMenuDLC_getItemInfo(0x335bd8UL, (void *)static_cast<void (*)(CMenuDLC *)>(&CMenuDLC_getItemInfo));
