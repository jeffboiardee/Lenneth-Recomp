#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuTitle @ 0x43f0a4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuTitle_CMenuTitle() */

void __thiscall CMenuTitle_CMenuTitle(CMenuTitle *self)

{
  undefined *puVar1;
  undefined8 uVar2;
  undefined *puVar3;
  undefined4 uVar4;
  int iVar5;
  CSSBPManager *this_00;
  CVPDataBase *pCVar6;
  
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  uVar2 = (decltype(uVar2))lift_load(&_DAT_009dd340, 0, 8);
  puVar1 = (*(unsigned char **)&PTR_vtable_00bc5380) + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = lift_load(&_UNK_009dd348, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar2;
  *(undefined **)self = puVar1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x108) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  *(undefined8 *)(((unsigned char *)self) + 0x10c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x114) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x164) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x168) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x16c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x178) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x180) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x70) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xbc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb4) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x15f) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x158) = 0;
                    /* try { // try from 0043f13c to 0043f16b has its CatchHandler @ 0043f2f8 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMainMenuTitleIDTitle_Main");
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  *(undefined4 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x114) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_00 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_00 == (CSSBPManager *)0x0) {
    this_00 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043f170 to 0043f173 has its CatchHandler @ 0043f2e4 */
    CSSBPManager_CSSBPManager(this_00);
    *(CSSBPManager **)puVar1 = this_00;
  }
                    /* try { // try from 0043f178 to 0043f1bb has its CatchHandler @ 0043f2f8 */
  uVar4 = (decltype(uVar4))CSSBPManager_CreateGroup(this_00);
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar4;
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_game_layer_00bc4868, 0, 8);
  FrameWallNode_checkCreate(*(Node **)((*(unsigned char **)&PTR_s_game_layer_00bc4868) + 8),0x20000000);
  /* NOTE: hand-fixed: setMapName(FrameWallNode::getInstance(), -1) (x0 = instance pointer, w1 = -1 per disasm 0x33f19c) */
  FrameWallNode_setMapName((FrameWallNode *)FrameWallNode_getInstance(),-1);
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  pCVar6 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar6 == (CVPDataBase *)0x0) {
    pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043f1c0 to 0043f1c3 has its CatchHandler @ 0043f2e0 */
    CVPDataBase_CVPDataBase(pCVar6);
    *(CVPDataBase **)puVar1 = pCVar6;
  }
                    /* try { // try from 0043f1c8 to 0043f1e3 has its CatchHandler @ 0043f2f8 */
  CVPDataBase_SetTitleScreen(pCVar6,true);
  pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar1);
  if (pCVar6 == (CVPDataBase *)0x0) {
    pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043f1e8 to 0043f1eb has its CatchHandler @ 0043f2dc */
    CVPDataBase_CVPDataBase(pCVar6);
    *(CVPDataBase **)puVar1 = pCVar6;
  }
                    /* try { // try from 0043f1f0 to 0043f20b has its CatchHandler @ 0043f2f8 */
  CVPDataBase_setPrologFlag(pCVar6,false);
  pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar1);
  if (pCVar6 == (CVPDataBase *)0x0) {
    pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043f210 to 0043f213 has its CatchHandler @ 0043f2d8 */
    CVPDataBase_CVPDataBase(pCVar6);
    *(CVPDataBase **)puVar1 = pCVar6;
  }
                    /* try { // try from 0043f218 to 0043f233 has its CatchHandler @ 0043f2f8 */
  CVPDataBase_setIsPushSkipButton(pCVar6,false);
  pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar1);
  if (pCVar6 == (CVPDataBase *)0x0) {
    pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043f238 to 0043f23b has its CatchHandler @ 0043f2d4 */
    CVPDataBase_CVPDataBase(pCVar6);
    *(CVPDataBase **)puVar1 = pCVar6;
  }
                    /* try { // try from 0043f240 to 0043f273 has its CatchHandler @ 0043f2f8 */
  CVPDataBase_setIsSeraficMode(pCVar6,false);
  Lib_GameManager_setGameViewMode(1);
  LiteDrawScreenFill_init(0x20000001,*(Node **)(puVar3 + 8));
  pCVar6 = (CVPDataBase *)(*(CVPDataBase **)puVar1);
  if (pCVar6 == (CVPDataBase *)0x0) {
    pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043f278 to 0043f27b has its CatchHandler @ 0043f2d0 */
    CVPDataBase_CVPDataBase(pCVar6);
    *(CVPDataBase **)puVar1 = pCVar6;
  }
                    /* try { // try from 0043f280 to 0043f29b has its CatchHandler @ 0043f2f8 */
  CVPDataBase_createCommonBackScreen(0x2706);  // NOTE: hand-fixed: member call (x0=this, w1=9990); the body uses neither
  if (*(long *)puVar1 == 0) {
    pCVar6 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043f2a0 to 0043f2a3 has its CatchHandler @ 0043f2cc */
    CVPDataBase_CVPDataBase(pCVar6);
    *(CVPDataBase **)puVar1 = pCVar6;
  }
                    /* try { // try from 0043f2a8 to 0043f2b3 has its CatchHandler @ 0043f2f8 */
  CVPDataBase_changeCommonBackScreenAlpha(0.0);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x180) = 0x1;
  return;
}


static lift_fn_register lift_reg_CMenuTitle_CMenuTitle(0x33f0a4UL, (void *)static_cast<void (*)(CMenuTitle *)>(&CMenuTitle_CMenuTitle));
