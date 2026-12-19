#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_00483ae4(...);
// CMenuCampCharaStateEquChange @ 0x481cf4

/* WARNING: Type propagation algorithm not settling */
/* CMenuCampCharaStateEquChange_CMenuCampCharaStateEquChange(CMenuCampMain*, CampDataBaseManager*)
    */

void __thiscall
CMenuCampCharaStateEquChange_CMenuCampCharaStateEquChange(CMenuCampCharaStateEquChange *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  void *pvVar1;
  undefined4 *puVar2;
  undefined8 *puVar3;
  long lVar4;
  undefined *puVar5;
  bool bVar6;
  undefined4 uVar7;
  int iVar8;
  ScrollModule *this_00;
  undefined8 uVar9;
  Node *pNVar10;
  LoopScrollAttachment *pLVar11;
  unsigned char CVar12;
  long lVar13;
  ulong uVar14;
  ulong uVar15;
  StInfoSSAE *this_01;
  CSprSSBP *this_02;
  int iVar16;
  undefined8 uVar17;
  CSSBPManager *this_03;
  float fVar18;
    alignas(8) unsigned char frame_198[0x18];
  StInfoSSAE *local_180;
  undefined8 uStack_178;
  short local_16c;
  short local_16a;
  short local_168;
  short local_166;
  short local_164;
  short local_162;
  short local_160;
  short local_15e;
  short local_15c;
  short local_15a;
  byte local_e4;
  char acStack_90 [16];
  long local_80;
  
  lVar4 = tpidr_el0;
  local_80 = *(long *)(lVar4 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc45a8) + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x114) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x120) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x124) = 0xffffffff;
  *(undefined8 *)(((unsigned char *)self) + 0xf0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x148) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x140) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x158) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x150) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x168) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x160) = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x38;
                    /* try { // try from 00481d88 to 00481d9f has its CatchHandler @ 004827b4 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Chara_State_Equ_Change");
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 00481da4 to 00481dd3 has its CatchHandler @ 00482778 */
  ScrollModule_ScrollModule(this_00,340.0,428.0,0x2788,600.0,525.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 0x138) = this_00;
                    /* try { // try from 00481dd8 to 00481dff has its CatchHandler @ 004827b4 */
  ScrollModule_addScrollBar(this_00,0x2788,16.0);
  puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_03 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_03 == (CSSBPManager *)0x0) {
    this_03 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00481e04 to 00481e07 has its CatchHandler @ 00482748 */
    CSSBPManager_CSSBPManager(this_03);
    *(CSSBPManager **)puVar5 = this_03;
  }
                    /* try { // try from 00481e0c to 00481e47 has its CatchHandler @ 004827b4 */
  uVar7 = (decltype(uVar7))CSSBPManager_CreateGroup(this_03);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar7;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),
             (StSSAETbl *)lift_load(&PTR_CMenuCampCharaStateEquChangePosTbl_00bc1718, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),8,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 00481e50 to 00481f27 has its CatchHandler @ 004827b0 */
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),0x2711);
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x80) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),0x2711);
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x88) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2711);
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x90) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2711);
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x98) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),0x2711);
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xa0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0x2711);
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xa8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),0x2711);
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),*(int *)(((unsigned char *)self) + 0x60));
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xb0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),0x2711);
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),*(int *)(((unsigned char *)self) + 0x60));
  }
                    /* try { // try from 00481f2c to 00481fb3 has its CatchHandler @ 004827b4 */
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),0x2779);
  this_01 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0xb8) = this_01;
  fVar18 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(this_01,fVar18,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xb8) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),0x2788);
  *(long *)(((unsigned char *)self) + 200) = *(long *)(((unsigned char *)self) + 0x88);
  *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x88) + 5) = 0;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 200),1,false);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 200),2,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 200),0x2788);
  iVar8 = *(int *)(((unsigned char *)param_1) + 0x1a4);
  *(int *)(((unsigned char *)self) + 0x118) = iVar8;
  uVar7 = *(undefined4 *)(((unsigned char *)param_1) + 0x1b4);
  *(undefined4 *)(((unsigned char *)self) + 0x11c) = uVar7;
  switch(uVar7) {
  case 0:
                    /* try { // try from 00481fe8 to 00481fef has its CatchHandler @ 00482744 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar8);
    local_168 = local_16c;
    break;
  case 1:
                    /* try { // try from 004826c0 to 004826c7 has its CatchHandler @ 0048272c */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar8);
    local_168 = local_16a;
    break;
  case 2:
                    /* try { // try from 0048201c to 00482023 has its CatchHandler @ 0048273c */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar8);
    break;
  case 3:
                    /* try { // try from 00482690 to 00482697 has its CatchHandler @ 00482734 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar8);
    local_168 = local_166;
    break;
  case 4:
                    /* try { // try from 00482000 to 00482007 has its CatchHandler @ 00482740 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar8);
    local_168 = local_164;
    break;
  case 5:
                    /* try { // try from 004826d8 to 004826df has its CatchHandler @ 00482728 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar8);
    local_168 = local_162;
    break;
  case 6:
                    /* try { // try from 004826f0 to 004826f7 has its CatchHandler @ 00482724 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar8);
    local_168 = local_160;
    break;
  case 7:
                    /* try { // try from 004826a8 to 004826af has its CatchHandler @ 00482730 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar8);
    local_168 = local_15e;
    break;
  case 8:
                    /* try { // try from 00482708 to 0048270f has its CatchHandler @ 00482720 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar8);
    local_168 = local_15c;
    break;
  case 9:
                    /* try { // try from 00482034 to 0048203b has its CatchHandler @ 00482738 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar8);
    local_168 = local_15a;
    break;
  default:
    goto switchD_00481fe0_default;
  }
  if (local_168 == 0) {
switchD_00481fe0_default:
    CVar12 = (unsigned char)0x0;
  }
  else {
    CVar12 = (unsigned char)0x1;
  }
  ((unsigned char *)self)[0x120] = CVar12;
  *(StInfoSSAE **)(((unsigned char *)self) + 0xd0) = *(StInfoSSAE **)(((unsigned char *)self) + 0x90);
                    /* try { // try from 00482054 to 004820ef has its CatchHandler @ 004827b8 */
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2788);
  if (((unsigned char *)self)[0x120] == (unsigned char)0x0) {
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xd0) + 5) = 0;
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),2,false);
  }
  else {
    *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xd0) + 5) = 0x101;
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),1,false);
  }
  uVar17 = *(undefined8 *)(((unsigned char *)self) + 0xa0);
  uVar9 = (decltype(uVar9))CampDataBaseManager_getCharaName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x118));
  CSprSSBP_StInfoSSAE_SetString((int)uVar17,(char *)0x0,uVar9);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0x277b);
  FLabel_addPosition(*(FLabel **)(*(long *)(((unsigned char *)self) + 0xa0) + 0x8d8),-14.0,3.0);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xa0),(char *)0x1b,
             *(undefined8 *)lift_load(&PTR_CampLongTapMes6_00bc5750, 0, 8));
                    /* try { // try from 004820f8 to 004820ff has its CatchHandler @ 00482774 */
  CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x118));
  if ((local_e4 >> 1 & 1) == 0) {
                    /* try { // try from 0048210c to 00482167 has its CatchHandler @ 004827b8 */
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0,false);
  }
  else {
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),1,false);
  }
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),*(int *)(((unsigned char *)self) + 0x118) + -1,false)
  ;
  CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),false);
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x128) = 0;
  CampDataBaseManager_getSelectableEquList(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x118),*(int *)(((unsigned char *)self) + 0x11c),0,
             (void *)(((unsigned char *)self) + 0x140));
  lVar13 = *(long *)(((unsigned char *)self) + 0x140);
  if (*(long *)(((unsigned char *)self) + 0x148) != lVar13) {
    uVar14 = 0;
    uVar15 = 1;
    do {
      uVar7 = *(undefined4 *)(lVar13 + uVar14 * 4);
      local_180 = (StInfoSSAE *)CONCAT44((*(uint32_t *)((char *)&local_180 + 4)),uVar7);
      puVar2 = (undefined4 *)(*(undefined4 **)(((unsigned char *)self) + 0xe0));
      if (puVar2 == *(undefined4 **)(((unsigned char *)self) + 0xe8)) {
                    /* try { // try from 004821b4 to 004821bf has its CatchHandler @ 004827a8 */
        lift_vector_push_back<CMenuCampCharaStateEquChange::EQU_BUTTON>((void
                    *)(((unsigned char *)self) + 0xd8),(EQU_BUTTON *)&local_180);
      }
      else {
        *puVar2 = uVar7;
        *(undefined4 **)(((unsigned char *)self) + 0xe0) = puVar2 + 1;
      }
      lVar13 = *(long *)(((unsigned char *)self) + 0x140);
      bVar6 = uVar15 < (ulong)(*(long *)(((unsigned char *)self) + 0x148) - lVar13 >> 2);
      uVar14 = uVar15;
      uVar15 = (ulong)((int)uVar15 + 1);
    } while (bVar6);
  }
  *(undefined4 *)(((unsigned char *)self) + 0x108) = 0;
                    /* try { // try from 004821cc to 004821e3 has its CatchHandler @ 004827b8 */
  ScrollModule_createLoopScrollAttachment(*(ScrollModule **)(((unsigned char *)self) + 0x138),1,7,120.0,16.0);
  iVar16 = 0;
  iVar8 = 0xe8;
  do {
    this_02 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 00482254 to 0048231b has its CatchHandler @ 004827c8 */
    pNVar10 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0x138));
    local_180 = (StInfoSSAE *)CSprSSBP_CreateSSAE(this_02,"camp_btn_item_list",0x2788,pNVar10);
    CSprSSBP_StInfoSSAE_AddAnime(local_180,"01_wait",0);
    CSprSSBP_StInfoSSAE_AddAnime(local_180,"02_tap",0);
    CSprSSBP_StInfoSSAE_AddAnime(local_180,"03_sel",0);
    CSprSSBP_StInfoSSAE_AddAnime(local_180,"04_none",0);
    CSprSSBP_StInfoSSAE_SetGroup(local_180,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPos(local_180,331.0,(float)iVar8);
    CSprSSBP_StInfoSSAE_BindTouch(local_180,-0x125,-0x37,0x125,0x37);
    pLVar11 = (LoopScrollAttachment *)
              ScrollModule_getLoopScrollAttachment(*(ScrollModule **)(((unsigned char *)self) + 0x138));
    LoopScrollAttachment_addButton(pLVar11,local_180,iVar16);
    FLabel_addPositionY(*(FLabel **)(((unsigned char *)local_180) + 0x928),-1.0);
    puVar3 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xf8));
    if (puVar3 == *(undefined8 **)(((unsigned char *)self) + 0x100)) {
      lift_vector_push_back<CMenuCampCharaStateEquChange::ITEM_BUTTONS>((void
                  *)(((unsigned char *)self) + 0xf0),(ITEM_BUTTONS *)&local_180);
    }
    else {
      puVar3[1] = (undefined8)(uStack_178);
      *puVar3 = (undefined8)(local_180);
      *(undefined8 **)(((unsigned char *)self) + 0xf8) = puVar3 + 2;
    }
    iVar8 = iVar8 + 0x78;
    iVar16 = iVar16 + 1;
  } while (iVar8 != 0x430);
  *(int *)(((unsigned char *)self) + 0x10c) = (int)((ulong)(*(long *)(((unsigned char *)self) + 0x148) - *(long *)(((unsigned char *)self) + 0x140)) >> 2);
                    /* try { // try from 00482334 to 00482387 has its CatchHandler @ 004827b8 */
  pLVar11 = (LoopScrollAttachment *)
            ScrollModule_getLoopScrollAttachment(*(ScrollModule **)(((unsigned char *)self) + 0x138));
  LoopScrollAttachment_calcMaxScrollVal(pLVar11,*(int *)(((unsigned char *)self) + 0x10c),0x1ac,0x20d,331.0,232.0,0.0,120.0);
  CMenuCampCharaStateEquChange_buttonUpdate(self);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xa0),(char *)0x1,"-----");
  uVar9 = *(undefined8 *)(((unsigned char *)self) + 0xa0);
                    /* try { // try from 00482394 to 004823b7 has its CatchHandler @ 004827a4 */
  CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x118));
  FUN_00483ae4(acStack_90);
  lift_string_lift_string(((lift_string *)frame_198),acStack_90);
  pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
  if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
  }
                    /* try { // try from 004823cc to 004823d7 has its CatchHandler @ 00482760 */
  CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x2,pvVar1);
  if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_198 + 0x10))));
  }
  uVar9 = *(undefined8 *)(((unsigned char *)self) + 0xa0);
                    /* try { // try from 004823f4 to 00482417 has its CatchHandler @ 004827a0 */
  CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x118));
  FUN_00483ae4(acStack_90);
  lift_string_lift_string(((lift_string *)frame_198),acStack_90);
  pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
  if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
  }
                    /* try { // try from 0048242c to 00482437 has its CatchHandler @ 0048275c */
  CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x3,pvVar1);
  if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_198 + 0x10))));
  }
  uVar9 = *(undefined8 *)(((unsigned char *)self) + 0xa0);
                    /* try { // try from 00482454 to 00482477 has its CatchHandler @ 0048279c */
  CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x118));
  FUN_00483ae4(acStack_90);
  lift_string_lift_string(((lift_string *)frame_198),acStack_90);
  pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
  if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
  }
                    /* try { // try from 0048248c to 00482497 has its CatchHandler @ 00482758 */
  CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x4,pvVar1);
  if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_198 + 0x10))));
  }
  uVar9 = *(undefined8 *)(((unsigned char *)self) + 0xa0);
                    /* try { // try from 004824b4 to 004824d7 has its CatchHandler @ 00482798 */
  CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x118));
  FUN_00483ae4(acStack_90);
  lift_string_lift_string(((lift_string *)frame_198),acStack_90);
  pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
  if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
  }
                    /* try { // try from 004824ec to 004824f7 has its CatchHandler @ 00482754 */
  CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x5,pvVar1);
  if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_198 + 0x10))));
  }
  uVar9 = *(undefined8 *)(((unsigned char *)self) + 0xa0);
                    /* try { // try from 00482514 to 00482537 has its CatchHandler @ 00482794 */
  CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x118));
  FUN_00483ae4(acStack_90);
  lift_string_lift_string(((lift_string *)frame_198),acStack_90);
  pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
  if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
  }
                    /* try { // try from 0048254c to 00482557 has its CatchHandler @ 00482750 */
  CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x6,pvVar1);
  if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_198 + 0x10))));
  }
  uVar9 = *(undefined8 *)(((unsigned char *)self) + 0xa0);
                    /* try { // try from 00482574 to 00482597 has its CatchHandler @ 00482790 */
  CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x118));
  FUN_00483ae4(acStack_90);
  lift_string_lift_string(((lift_string *)frame_198),acStack_90);
  pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
  if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
  }
                    /* try { // try from 004825ac to 004825b7 has its CatchHandler @ 0048274c */
  CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x7,pvVar1);
  if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_198 + 0x10))));
  }
                    /* try { // try from 004825d4 to 0048264b has its CatchHandler @ 004827ac */
  iVar8 = CampDataBaseManager_getCharaEquWpn(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x118),
                     *(int *)(((unsigned char *)self) + 0x11c));
  uVar9 = *(undefined8 *)(((unsigned char *)self) + 0xa0);
  if (iVar8 == 0) {
    CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x1a,"-----");
  }
  else {
    uVar17 = (decltype(uVar17))CampDataBaseManager_getItemName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar8);
    CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x1a,uVar17);
  }
  FLabel_addPositionY(*(FLabel **)(*(long *)(((unsigned char *)self) + 0xa0) + 0x10f8),-2.0);
  FLabel_addPositionY(*(FLabel **)(*(long *)(((unsigned char *)self) + 0xa0) + 0x928),-4.0);
  *(undefined4 *)(((unsigned char *)self) + 0x124) = 0xffffffff;
  CMenuCampCharaStateEquChange_UpdateEquButtonString(self);
  CMenuCampCharaStateEquChange_UpdateParamString(self);
  ((unsigned char *)self)[300] = (unsigned char)0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  if (*(long *)(lVar4 + 0x28) != local_80) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCampCharaStateEquChange_CMenuCampCharaStateEquChange(0x381cf4UL, (void *)static_cast<void (*)(CMenuCampCharaStateEquChange *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampCharaStateEquChange_CMenuCampCharaStateEquChange));
