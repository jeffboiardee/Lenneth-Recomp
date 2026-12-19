#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuBattleMain @ 0x44fc38

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuBattleMain_CMenuBattleMain() */

void __thiscall CMenuBattleMain_CMenuBattleMain(CMenuBattleMain *self)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined *puVar3;
  undefined4 uVar4;
  CSSBPManager *this_00;
  CVPDataBase *pCVar5;
  
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  puVar3 = (decltype(puVar3))lift_load(&PTR_vtable_00bc4838, 0, 8);
  uVar2 = (decltype(uVar2))lift_load(&_UNK_009dd348, 0, 8);
  uVar1 = (decltype(uVar1))lift_load(&_DAT_009dd340, 0, 8);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  *(undefined **)self = puVar3 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = uVar2;
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar1;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0xc;
                    /* try { // try from 0044fc88 to 0044fcaf has its CatchHandler @ 0044fdc8 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDBattle_Main");
  *(unsigned char *)((char *)((unsigned char *)self) + 0x204) = 0x1;
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_00 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_00 == (CSSBPManager *)0x0) {
    this_00 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0044fcb4 to 0044fcb7 has its CatchHandler @ 0044fdb8 */
    CSSBPManager_CSSBPManager(this_00);
    *(CSSBPManager **)puVar3 = this_00;
  }
                    /* try { // try from 0044fcbc to 0044fce7 has its CatchHandler @ 0044fdc8 */
  uVar4 = (decltype(uVar4))CSSBPManager_CreateGroup(this_00);
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar4;
  *(undefined4 *)(((unsigned char *)self) + 0x1cc) = 0xb4;
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  pCVar5 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar5 == (CVPDataBase *)0x0) {
    pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0044fcec to 0044fcef has its CatchHandler @ 0044fdb4 */
    CVPDataBase_CVPDataBase(pCVar5);
    *(CVPDataBase **)puVar3 = pCVar5;
  }
  ((unsigned char *)self)[0x1c8] = (unsigned char)(*(int *)(((unsigned char *)pCVar5) + 0x18) != 0);
                    /* try { // try from 0044fd04 to 0044fd8f has its CatchHandler @ 0044fdc8 */
  CVPDataBase_InitBattleInfo(pCVar5);
  *(undefined4 *)(((unsigned char *)self) + 0x1d8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x1d4) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1f0) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1d0) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 0x68) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x6c) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x1f8) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  *(undefined8 *)(((unsigned char *)self) + 0x70) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  GControlPad__setEnableVPadCtrl(false);
  GControlPad__setEnableGPadCtrl(true);
  *(undefined2 *)(((unsigned char *)self) + 0x200) = 0;
  if (*(byte *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x122e) < 4) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0x200) = 0x1;
  }
  *(undefined2 *)(((unsigned char *)self) + 0x202) = 0x101;
  *(undefined4 *)(((unsigned char *)self) + 0x205) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x209) = 0x0;
  pCVar5 = (CVPDataBase *)(*(CVPDataBase **)puVar3);
  if (pCVar5 == (CVPDataBase *)0x0) {
    pCVar5 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0044fd94 to 0044fd97 has its CatchHandler @ 0044fdb0 */
    CVPDataBase_CVPDataBase(pCVar5);
    *(CVPDataBase **)puVar3 = pCVar5;
  }
  ((unsigned char *)pCVar5)[0xa5d] = (unsigned char)0x0;
  return;
}


static lift_fn_register lift_reg_CMenuBattleMain_CMenuBattleMain(0x34fc38UL, (void *)static_cast<void (*)(CMenuBattleMain *)>(&CMenuBattleMain_CMenuBattleMain));
