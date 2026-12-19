#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuBattleWinMain @ 0x44cb8c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuBattleWinMain_CMenuBattleWinMain() */

void __thiscall CMenuBattleWinMain_CMenuBattleWinMain(CMenuBattleWinMain *self)

{
  undefined8 uVar1;
  undefined *puVar2;
  CSprSSBP *pCVar3;
  StInfoSSAE *pSVar4;
  CWinGems *this_00;
  CSSBPManager *pCVar5;
  
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  puVar2 = (decltype(puVar2))lift_load(&PTR_vtable_00bc19a8, 0, 8);
  uVar1 = (decltype(uVar1))lift_load(&_DAT_009dd340, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = lift_load(&_UNK_009dd348, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar1;
  *(undefined **)self = puVar2 + 0x10;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x15;
                    /* try { // try from 0044cbe0 to 0044cbeb has its CatchHandler @ 0044ce98 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDBattle_Win");
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar5 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar5 == (CSSBPManager *)0x0) {
                    /* try { // try from 0044cbfc to 0044cc03 has its CatchHandler @ 0044ce9c */
    pCVar5 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0044cc08 to 0044cc0b has its CatchHandler @ 0044ce84 */
    CSSBPManager_CSSBPManager(pCVar5);
    *(CSSBPManager **)puVar2 = pCVar5;
  }
                    /* try { // try from 0044cc10 to 0044cc97 has its CatchHandler @ 0044ce9c */
  pCVar3 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar5,2);
  pSVar4 = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar3,"btl_result01",500,(Node *)0x0);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x90) = pSVar4;
  CSprSSBP_StInfoSSAE_AddAnime(pSVar4,"01_in",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),"02_out",0);
  CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),640.0,336.0);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),false);
  uVar1 = (decltype(uVar1))lift_load(&DAT_009e3770, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = lift_load(&DAT_009e3770, 0, 8);
  pCVar5 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
  if (pCVar5 == (CSSBPManager *)0x0) {
    pCVar5 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0044cc9c to 0044cc9f has its CatchHandler @ 0044ce80 */
    CSSBPManager_CSSBPManager(pCVar5);
    *(CSSBPManager **)puVar2 = pCVar5;
  }
                    /* try { // try from 0044cca4 to 0044cd4b has its CatchHandler @ 0044ce9c */
  pCVar3 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar5,2);
  pSVar4 = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar3,"btl_result02",500,(Node *)0x0);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x98) = pSVar4;
  CSprSSBP_StInfoSSAE_AddAnime(pSVar4,"01_in",0);
  CSprSSBP_StInfoSSAE_AddAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),"02_out",0);
  CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),640.0,336.0);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),false);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x98),(char *)0x0,&DAT_00a0294f);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x98),(char *)0x1,&DAT_00a0294f);
  *(undefined8 *)(((unsigned char *)self) + 0xb4) = uVar1;
  pCVar5 = (CSSBPManager *)(*(CSSBPManager **)puVar2);
  if (pCVar5 == (CSSBPManager *)0x0) {
    pCVar5 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0044cd50 to 0044cd53 has its CatchHandler @ 0044ce7c */
    CSSBPManager_CSSBPManager(pCVar5);
    *(CSSBPManager **)puVar2 = pCVar5;
  }
                    /* try { // try from 0044cd58 to 0044ce37 has its CatchHandler @ 0044ce9c */
  pCVar3 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar5,2);
  pSVar4 = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar3,"btl_result03",500,(Node *)0x0);
  *(StInfoSSAE **)(((unsigned char *)self) + 0xa0) = pSVar4;
  CSprSSBP_StInfoSSAE_AddAnime(pSVar4,"01_in",0);
  CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),640.0,336.0);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),false);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xa0),(char *)0x0,&DAT_00a3a3e5);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xa0),(char *)0x1,&DAT_00a3a3e5);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xa0),(char *)0x2,&DAT_00a3a3e5);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xa0),(char *)0x3,&DAT_00a3a3e5);
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = uVar1;
  *(undefined8 *)(((unsigned char *)self) + 0x70) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
  this_00 = (CWinGems *)(lift_new(0x128));
  *(undefined4 *)(((unsigned char *)this_00) + 0x108) = 0;
  *(undefined4 *)(((unsigned char *)this_00) + 0x104) = 0;
  ((unsigned char *)this_00)[0x120] = (unsigned char)0x0;
  *(undefined8 *)(((unsigned char *)this_00) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)this_00) + 0x118) = 0x3f80000000000000;
  *(CWinGems **)(((unsigned char *)self) + 0x88) = this_00;
  CWinGems_Init(this_00);
  *(unsigned char *)((char *)((unsigned char *)self) + 0xf0) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xf8) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x100) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xf4) = 0x3f800000;
  *(undefined4 *)(((unsigned char *)self) + 0xfc) = 0x3f800000;
  *(undefined4 *)(((unsigned char *)self) + 0x104) = 0x3f800000;
  *(undefined8 *)(((unsigned char *)self) + 0x115) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  return;
}


static lift_fn_register lift_reg_CMenuBattleWinMain_CMenuBattleWinMain(0x34cb8cUL, (void *)static_cast<void (*)(CMenuBattleWinMain *)>(&CMenuBattleWinMain_CMenuBattleWinMain));
