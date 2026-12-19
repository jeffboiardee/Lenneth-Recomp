#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0043a244(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8);
// CMenuOptionInnerHelp @ 0x439c34

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuOptionInnerHelp_CMenuOptionInnerHelp(int, int) */

void __thiscall
CMenuOptionInnerHelp_CMenuOptionInnerHelp(CMenuOptionInnerHelp *self,int param_1,int param_2)

{
  CMenuOptionInnerHelp *pCVar1;
  char *pcVar2;
  long lVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined *puVar6;
  undefined4 uVar7;
  int iVar8;
  ScrollModule *this_00;
  CSprSSBP *this_01;
  FSprite *pFVar9;
  Node *pNVar10;
  undefined8 extraout_x1;
  undefined8 extraout_x1_00;
  void *extraout_x1_01;
  void *extraout_x1_02;
  void *extraout_x1_03;
  uint uVar11;
  StInfoSSAE *this_02;
  CSSBPManager *pCVar12;
  CMenuOptionInnerHelp *pCVar13;
  float fVar14;
    alignas(8) unsigned char frame_218[0x18];
  byte local_200 [16];
  char *local_1f0;
  char acStack_1e8 [200];
  char acStack_120 [200];
  long local_58;
  
  uVar5 = (decltype(uVar5))lift_load(&_UNK_009dd348, 0, 8);
  uVar4 = (decltype(uVar4))lift_load(&_DAT_009dd340, 0, 8);
  lVar3 = tpidr_el0;
  local_58 = *(long *)(lVar3 + 0x28);
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  puVar6 = (decltype(puVar6))lift_load(&PTR_vtable_00bc4358, 0, 8);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  *(undefined **)self = puVar6 + 0x10;
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = uVar5;
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar4;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x90) = 0x0;
  pCVar13 = (CMenuOptionInnerHelp *)(((unsigned char *)self) + 0x98);
  *(undefined8 *)pCVar13 = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 6;
                    /* try { // try from 00439cb4 to 00439cc7 has its CatchHandler @ 0043a230 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDTitle_Option");
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 00439ccc to 00439cff has its CatchHandler @ 0043a218 */
  ScrollModule_ScrollModule(this_00,640.0,400.0,0x271a,1218.0,533.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 0x88) = this_00;
                    /* try { // try from 00439d04 to 00439d2b has its CatchHandler @ 0043a230 */
  ScrollModule_addScrollBar(this_00,0x2724,0.0);
  puVar6 = (decltype(puVar6))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar12 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar12 == (CSSBPManager *)0x0) {
    pCVar12 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00439d30 to 00439d33 has its CatchHandler @ 0043a19c */
    CSSBPManager_CSSBPManager(pCVar12);
    *(CSSBPManager **)puVar6 = pCVar12;
  }
                    /* try { // try from 00439d38 to 00439d53 has its CatchHandler @ 0043a230 */
  uVar7 = (decltype(uVar7))CSSBPManager_CreateGroup(pCVar12);
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar7;
  pCVar12 = (CSSBPManager *)(*(CSSBPManager **)puVar6);
  if (pCVar12 == (CSSBPManager *)0x0) {
    pCVar12 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00439d58 to 00439d5b has its CatchHandler @ 0043a198 */
    CSSBPManager_CSSBPManager(pCVar12);
    *(CSSBPManager **)puVar6 = pCVar12;
  }
                    /* try { // try from 00439d60 to 00439d8b has its CatchHandler @ 0043a230 */
  this_01 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar12,0);
  pCVar1 = (CMenuOptionInnerHelp *)(((unsigned char *)self) + 0x68);
  CSprSSBP_AutoBindAnimationFromTbl(this_01,(StSSAETbl *)lift_load(&PTR_CMenuOptionInnerHelpPosTbl_00bc1470, 0, 8),(StInfoSSAE **)pCVar1,4,
             (void *)0x0,(StAutoBindOption *)0x0);
                    /* try { // try from 00439d94 to 00439deb has its CatchHandler @ 0043a228 */
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)pCVar1,0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),0x2711);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),0x2711);
  *(int *)(((unsigned char *)self) + 0xa8) = param_1;
  *(int *)(((unsigned char *)self) + 0xac) = param_2;
                    /* try { // try from 00439df4 to 00439e43 has its CatchHandler @ 0043a230 */
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),param_1,false);
  this_02 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x68));
  fVar14 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(this_02,fVar14,40.0);
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)pCVar1,1,false);
  *(undefined2 *)(*(StInfoSSAE **)((unsigned char *)pCVar1) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)pCVar1,0x2788);
  *(undefined8 *)pCVar13 = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  iVar8 = *(int *)(((unsigned char *)self) + 0xa8);
  if (iVar8 == 4) {
    uVar11 = *(uint *)(((unsigned char *)self) + 0xac);
    if ((uVar11 < 4) && (uVar11 != 1)) {
LAB_00439e9c:
                    /* try { // try from 00439ea4 to 00439ed7 has its CatchHandler @ 0043a22c */
      FUN_0043a244(acStack_120,extraout_x1,"cg/help/%d_%d_1.png",iVar8 + 1,uVar11 + 1);
      FUN_0043a244(acStack_1e8,extraout_x1_00,"cg/help/%d_%d_2.png",*(int *)(((unsigned char *)self) + 0xa8) + 1,
                   *(int *)(((unsigned char *)self) + 0xac) + 1);
      pFVar9 = (FSprite *)(lift_new(0x18));
                    /* try { // try from 00439ee0 to 00439ee3 has its CatchHandler @ 0043a1c8 */
      pNVar10 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0x88));
                    /* try { // try from 00439ee8 to 00439ef3 has its CatchHandler @ 0043a1c4 */
      lift_string_lift_string(((lift_string *)frame_218),acStack_120);
                    /* try { // try from 00439ef4 to 00439f03 has its CatchHandler @ 0043a1b4 */
      fine_lib_Lib_FileManager_getOSConvertPath((Lib_FileManager *)((lift_string *)frame_218),extraout_x1_01);
      pcVar2 = (char *)((ulong)local_200 | 1);
      if ((local_200[0] & 1) != 0) {
        pcVar2 = (char *)(local_1f0);
      }
                    /* try { // try from 00439f18 to 00439f27 has its CatchHandler @ 0043a1b0 */
      FSprite_FSprite(pFVar9,pNVar10,0x10000,pcVar2);
      *(FSprite **)pCVar13 = pFVar9;
      if ((local_200[0] & 1) != 0) {
        lift_delete(local_1f0);
      }
      if (((byte)((unsigned char *)frame_218)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_218 + 0x10))));
      }
                    /* try { // try from 00439f50 to 00439f9f has its CatchHandler @ 0043a22c */
      FSprite_setScale(*(FSprite **)pCVar13,1.13,1.13);
      FSprite_setAnchorPoint(*(FSprite **)pCVar13,0.0,1.0);
      FSprite_setPosition(*(FSprite **)pCVar13,65.0,584.0);
      ScrollModule_addSpriteDataAndCalcMaxHightAncTopLeft(*(ScrollModule **)(((unsigned char *)self) + 0x88),*(FSprite **)(((unsigned char *)self) + 0x98));
      pFVar9 = (FSprite *)(lift_new(0x18));
                    /* try { // try from 00439fa8 to 00439fab has its CatchHandler @ 0043a1ac */
      pNVar10 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0x88));
                    /* try { // try from 00439fb0 to 00439fbb has its CatchHandler @ 0043a1a8 */
      lift_string_lift_string(((lift_string *)frame_218),acStack_1e8);
                    /* try { // try from 00439fbc to 00439fcb has its CatchHandler @ 0043a1a4 */
      fine_lib_Lib_FileManager_getOSConvertPath((Lib_FileManager *)((lift_string *)frame_218),extraout_x1_02);
      pcVar2 = (char *)((ulong)local_200 | 1);
      if ((local_200[0] & 1) != 0) {
        pcVar2 = (char *)(local_1f0);
      }
                    /* try { // try from 00439fe0 to 00439fef has its CatchHandler @ 0043a1a0 */
      FSprite_FSprite(pFVar9,pNVar10,0x10000,pcVar2);
      *(FSprite **)(((unsigned char *)self) + 0xa0) = pFVar9;
      if ((local_200[0] & 1) != 0) {
        lift_delete(local_1f0);
      }
      if (((byte)((unsigned char *)frame_218)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_218 + 0x10))));
      }
                    /* try { // try from 0043a018 to 0043a08b has its CatchHandler @ 0043a22c */
      FSprite_setScale(*(FSprite **)(((unsigned char *)self) + 0xa0),1.13,1.13);
      FSprite_setAnchorPoint(*(FSprite **)(((unsigned char *)self) + 0xa0),0.0,1.0);
      FSprite_setPosition(*(FSprite **)(((unsigned char *)self) + 0xa0),65.0,-573.12);
      ScrollModule_addSpriteDataAndCalcMaxHightAncTopLeft(*(ScrollModule **)(((unsigned char *)self) + 0x88),*(FSprite **)(((unsigned char *)self) + 0xa0));
      goto LAB_0043a14c;
    }
  }
  else if (iVar8 == 5) {
    uVar11 = *(uint *)(((unsigned char *)self) + 0xac);
    if ((uVar11 | 2) == 3) goto LAB_00439e9c;
  }
  else if (iVar8 == 6) {
    uVar11 = *(uint *)(((unsigned char *)self) + 0xac);
    if (uVar11 < 5) goto LAB_00439e9c;
  }
  else {
    uVar11 = *(uint *)(((unsigned char *)self) + 0xac);
  }
  FUN_0043a244(acStack_120,extraout_x1,"cg/help/%d_%d.png",iVar8 + 1,uVar11 + 1);
  pFVar9 = (FSprite *)(lift_new(0x18));
                    /* try { // try from 0043a094 to 0043a097 has its CatchHandler @ 0043a208 */
  pNVar10 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0x88));
                    /* try { // try from 0043a09c to 0043a0a7 has its CatchHandler @ 0043a204 */
  lift_string_lift_string(((lift_string *)frame_218),acStack_120);
                    /* try { // try from 0043a0a8 to 0043a0b7 has its CatchHandler @ 0043a1ec */
  fine_lib_Lib_FileManager_getOSConvertPath((Lib_FileManager *)((lift_string *)frame_218),extraout_x1_03);
  pcVar2 = (char *)((ulong)local_200 | 1);
  if ((local_200[0] & 1) != 0) {
    pcVar2 = (char *)(local_1f0);
  }
                    /* try { // try from 0043a0cc to 0043a0db has its CatchHandler @ 0043a1cc */
  FSprite_FSprite(pFVar9,pNVar10,0x10000,pcVar2);
  *(FSprite **)pCVar13 = pFVar9;
  if ((local_200[0] & 1) != 0) {
    lift_delete(local_1f0);
  }
  if (((byte)((unsigned char *)frame_218)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_218 + 0x10))));
  }
                    /* try { // try from 0043a104 to 0043a153 has its CatchHandler @ 0043a22c */
  FSprite_setScale(*(FSprite **)pCVar13,1.13,1.13);
  FSprite_setAnchorPoint(*(FSprite **)pCVar13,0.0,1.0);
  FSprite_setPosition(*(FSprite **)pCVar13,65.0,584.0);
  ScrollModule_addSpriteDataAndCalcMaxHightAncTopLeft(*(ScrollModule **)(((unsigned char *)self) + 0x88),*(FSprite **)(((unsigned char *)self) + 0x98));
LAB_0043a14c:
  iVar8 = ScrollModule_getScrollMaxVal(*(ScrollModule **)(((unsigned char *)self) + 0x88));
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  ((unsigned char *)self)[0x90] = (unsigned char)(0 < iVar8);
  if (*(long *)(lVar3 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuOptionInnerHelp_CMenuOptionInnerHelp(0x339c34UL, (void *)static_cast<void (*)(CMenuOptionInnerHelp *, int, int)>(&CMenuOptionInnerHelp_CMenuOptionInnerHelp));
