#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_0048d6b8(...);
// CMenuCampItemCreate @ 0x4899dc

/* CMenuCampItemCreate_CMenuCampItemCreate(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampItemCreate_CMenuCampItemCreate(CMenuCampItemCreate *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  undefined *puVar1;
  CMenuCampItemCreate *pCVar2;
  long lVar3;
  undefined4 uVar4;
  ScrollModule *this_00;
  StInfoSSAE *pSVar5;
  void *pvVar6;
  Node *pNVar7;
  LoopScrollAttachment *this_01;
  int iVar8;
  ulong uVar9;
  undefined8 *puVar10;
  ulong uVar11;
  long lVar12;
  CMenuCampItemCreate *pCVar13;
  CSSBPManager *this_02;
  undefined8 uVar14;
  void *pvVar15;
  CSprSSBP *this_03;
  size_t sVar16;
  uint uVar17;
  int iVar18;
  ulong uVar19;
  float fVar20;
  lift_vreg auVar21;
    alignas(8) unsigned char frame_90[0x18];
  char acStack_78 [16];
  long local_68;
  
  lVar3 = tpidr_el0;
  local_68 = *(long *)(lVar3 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar1 = (*(unsigned char **)&PTR_vtable_00bc1638) + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xe0) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xf0) = 0x0;
  *(undefined **)self = puVar1;
  pCVar13 = (CMenuCampItemCreate *)(((unsigned char *)self) + 0xf8);
  *(undefined8 *)pCVar13 = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x10c) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xd0) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x128) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x120) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x138) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x130) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x148) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x140) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x158) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x150) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x168) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x160) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x178) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x170) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x188) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x180) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x198) = 0;
  *(undefined8 *)(((unsigned char *)self) + 400) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1a8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1a0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1b8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1b0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1c4) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1bc) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1d0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1d8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x1e8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1e0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1f8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1f0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x208) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x218) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x210) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x228) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x220) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x230) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x2b;
                    /* try { // try from 00489ac4 to 00489adb has its CatchHandler @ 0048a364 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Item_Create");
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 00489ae0 to 00489b0f has its CatchHandler @ 0048a348 */
  ScrollModule_ScrollModule(this_00,340.0,428.0,0x271a,600.0,525.0,(Node *)0x0);
  *(ScrollModule **)pCVar13 = this_00;
                    /* try { // try from 00489b18 to 00489b3f has its CatchHandler @ 0048a364 */
  ScrollModule_addScrollBar(this_00,0x271a,16.0);
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_02 == (CSSBPManager *)0x0) {
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00489b44 to 00489b47 has its CatchHandler @ 0048a330 */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar1 = this_02;
  }
                    /* try { // try from 00489b4c to 00489b8b has its CatchHandler @ 0048a364 */
  uVar4 = (decltype(uVar4))CSSBPManager_CreateGroup(this_02);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar4;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),(StSSAETbl *)lift_load(&PTR_CMenuCampItemCreatePosTbl_00bbfec8, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),9,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 00489b98 to 00489c87 has its CatchHandler @ 0048a360 */
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x80) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x88) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x90) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x98) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xa0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xa8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xb0) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),0x2711);
  }
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0xb8) != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb8),0x2711);
  }
                    /* try { // try from 00489c98 to 00489de7 has its CatchHandler @ 0048a364 */
  pSVar5 = (StInfoSSAE *)
           CSprSSBP_CreateSSAE(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),"camp_item02",0x2789,
                      *(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8));
  *(StInfoSSAE **)(((unsigned char *)self) + 0x218) = pSVar5;
  CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"only_equ",0);
  CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)self) + 0x218),*(int *)(((unsigned char *)self) + 0x60));
  CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)(((unsigned char *)self) + 0x218),640.0,360.0);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x218),false);
  pSVar5 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0x1f0) = pSVar5;
  fVar20 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar5,fVar20,40.0);
  pCVar2 = (CMenuCampItemCreate *)(((unsigned char *)self) + 0x1f0);
  *(undefined2 *)(*(long *)((unsigned char *)pCVar2) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)pCVar2,1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)pCVar2,0x2788);
  *(long *)(((unsigned char *)self) + 0x1f8) = *(long *)(((unsigned char *)self) + 0x88);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x88) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x1f8),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x1f8),0x2788);
  *(long *)(((unsigned char *)self) + 0x200) = *(long *)(((unsigned char *)self) + 0x90);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x90) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x200),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x200),0x2788);
  *(long *)(((unsigned char *)self) + 0x208) = *(long *)(((unsigned char *)self) + 0x98);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x98) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x208),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x208),0x2788);
  *(long *)(((unsigned char *)self) + 0x210) = *(long *)(((unsigned char *)self) + 0xa0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xa0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x210),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x210),0x2788);
  uVar14 = *(undefined8 *)(((unsigned char *)self) + 0xb0);
                    /* try { // try from 00489df0 to 00489e17 has its CatchHandler @ 0048a358 */
  auVar21 = CampDataBaseManager_getMatPower(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68));
  FUN_0048d6b8(acStack_78,LIFT_LANE(auVar21, 8, 8),"%u",LIFT_LANE(auVar21, 0, 8) & 0xffffffff);
  lift_string_lift_string
            ((lift_string *)
             ((ushort *)((char *)frame_90 + 0x0)),acStack_78);
  pvVar15 = (void *)((ulong)((ushort *)((char *)frame_90 + 0x0)) | 1);
  if (((*((ushort *)((char *)frame_90 + 0x0))) & 1) != 0) {
    pvVar15 = (*((void **)((char *)frame_90 + 0x10)));
  }
                    /* try { // try from 00489e2c to 00489e37 has its CatchHandler @ 0048a334 */
  CSprSSBP_StInfoSSAE_SetString((int)uVar14,(char *)0x0,pvVar15);
  if (((*((ushort *)((char *)frame_90 + 0x0))) & 1) != 0) {
    lift_delete((*((void **)((char *)frame_90 + 0x10))));
  }
                    /* try { // try from 00489e4c to 00489ef3 has its CatchHandler @ 0048a364 */
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xb0),(char *)0x5,&DAT_00a3a3e5);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xb0),(char *)0x6,&DAT_00a3a3e5);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xb0),(char *)0x7,&DAT_00a3a3e5);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0),0x277b);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xb0),(char *)0x8,
             *(undefined8 *)lift_load(&PTR_CampLongTapMes2_00bc24c8, 0, 8));
  *(long *)(((unsigned char *)self) + 0x220) = *(long *)(((unsigned char *)self) + 0xa8);
  *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xa8) + 5) = 0;
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x220),2,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x220),0x2788);
  *(undefined4 *)(((unsigned char *)self) + 0x1e8) = 0;
  uVar4 = (decltype(uVar4))CampDataBaseManager_getCSMode();
  *(undefined4 *)(((unsigned char *)self) + 0x22c) = uVar4;
  CampDataBaseManager_getCreatableItemList(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),(void *)(((unsigned char *)self) + 0x150),
             (void *)(((unsigned char *)self) + 0x168),(void *)(((unsigned char *)self) + 0x180),(void *)(((unsigned char *)self) + 0x198));
  uVar9 = *(long *)(((unsigned char *)self) + 0x158) - *(long *)(((unsigned char *)self) + 0x150) >> 2;
  *(int *)(((unsigned char *)self) + 0x148) = (int)uVar9;
  if ((uVar9 & 0xffffffff) < (ulong)(*(long *)(((unsigned char *)self) + 0x170) - *(long *)(((unsigned char *)self) + 0x168) >> 2)) {
    uVar9 = (ulong)(*(long *)(((unsigned char *)self) + 0x170) - *(long *)(((unsigned char *)self) + 0x168)) >> 2;
    *(int *)(((unsigned char *)self) + 0x148) = (int)uVar9;
  }
  uVar11 = uVar9 & 0xffffffff;
  uVar19 = *(long *)(((unsigned char *)self) + 0x188) - *(long *)(((unsigned char *)self) + 0x180) >> 2;
  if (uVar11 < uVar19) {
    uVar11 = uVar19 & 0xffffffff;
    *(int *)(((unsigned char *)self) + 0x148) = (int)uVar19;
    uVar9 = uVar19;
  }
  iVar8 = (int)uVar9;
  if (uVar11 < (ulong)(*(long *)(((unsigned char *)self) + 0x1a0) - *(long *)(((unsigned char *)self) + 0x198) >> 2)) {
    iVar8 = (int)((ulong)(*(long *)(((unsigned char *)self) + 0x1a0) - *(long *)(((unsigned char *)self) + 0x198)) >> 2);
    *(int *)(((unsigned char *)self) + 0x148) = iVar8;
  }
  if (iVar8 != 0) {
    uVar17 = 0;
    do {
      puVar10 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x118));
      if (puVar10 == *(undefined8 **)(((unsigned char *)self) + 0x120)) {
        pvVar15 = *(void **)(((unsigned char *)self) + 0x110);
        sVar16 = (long)puVar10 - (long)pvVar15;
        uVar9 = ((long)sVar16 >> 2) * -0x5555555555555555 + 1;
        if (0x1555555555555555 < uVar9) {
                    /* try { // try from 0048a31c to 0048a323 has its CatchHandler @ 0048a328 */
                    /* WARNING: Subroutine does not return */
          lift_unreachable();
        }
        lVar12 = (long)*(undefined8 **)(((unsigned char *)self) + 0x120) - (long)pvVar15 >> 2;
        uVar19 = 0x1555555555555555;
        if ((ulong)(lVar12 * -0x5555555555555555) < 0xaaaaaaaaaaaaaaa) {
          uVar11 = lVar12 * 0x5555555555555556;
          uVar19 = uVar9;
          if (uVar9 <= uVar11) {
            uVar19 = uVar11;
          }
          if (uVar19 != 0) goto LAB_0048a00c;
          pvVar6 = (void *)0x0;
        }
        else {
LAB_0048a00c:
                    /* try { // try from 0048a014 to 0048a017 has its CatchHandler @ 0048a35c */
          pvVar6 = (decltype(pvVar6))lift_new(uVar19 * 0xc);
        }
        puVar10 = (undefined8 *)((long)pvVar6 + ((long)sVar16 >> 2) * 4);
        *puVar10 = (undefined8)(0xffffffffffffffff);
        *(undefined1 *)(puVar10 + 1) = 0;
        *(undefined1 *)((long)puVar10 + 0xb) = (*((undefined1 *)((char *)frame_90 + 0x2)));
        *(ushort *)((long)puVar10 + 9) = (*((ushort *)((char *)frame_90 + 0x0)));
        if (0 < (long)sVar16) {
          memcpy((void *)((long)puVar10 - sVar16),pvVar15,sVar16);
        }
        *(void **)(((unsigned char *)self) + 0x110) = (void *)((long)puVar10 - sVar16);
        *(long *)(((unsigned char *)self) + 0x118) = (long)puVar10 + 0xc;
        *(void **)(((unsigned char *)self) + 0x120) = (void *)((long)pvVar6 + uVar19 * 0xc);
        if (pvVar15 != (void *)0x0) {
          lift_delete(pvVar15);
        }
      }
      else {
        *puVar10 = (undefined8)(0xffffffffffffffff);
        *(undefined1 *)(puVar10 + 1) = 0;
        *(undefined1 *)((long)puVar10 + 0xb) = (*((undefined1 *)((char *)frame_90 + 0x2)));
        *(ushort *)((long)puVar10 + 9) = (*((ushort *)((char *)frame_90 + 0x0)));
        *(long *)(((unsigned char *)self) + 0x118) = (long)puVar10 + 0xc;
      }
      uVar17 = uVar17 + 1;
    } while (uVar17 < *(uint *)(((unsigned char *)self) + 0x148));
  }
  *(undefined4 *)(((unsigned char *)self) + 0x140) = 0;
                    /* try { // try from 0048a088 to 0048a09f has its CatchHandler @ 0048a364 */
  ScrollModule_createLoopScrollAttachment(*(ScrollModule **)(((unsigned char *)self) + 0xf8),1,7,120.0,16.0);
  iVar18 = 0;
  iVar8 = 0xe8;
  do {
    this_03 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 0048a0fc to 0048a233 has its CatchHandler @ 0048a368 */
    pNVar7 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xf8));
    pSVar5 = (StInfoSSAE *)CSprSSBP_CreateSSAE(this_03,"camp_btn_item_list",0x2788,pNVar7);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"01_wait",0);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"02_tap",0);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"03_sel",0);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar5,"04_none",0);
    CSprSSBP_StInfoSSAE_SetGroup(pSVar5,*(int *)(((unsigned char *)self) + 0x60));
    CSprSSBP_StInfoSSAE_SetPos(pSVar5,331.0,(float)iVar8);
    CSprSSBP_StInfoSSAE_BindTouch(pSVar5,-0x125,-0x37,0x125,0x37);
    this_01 = (LoopScrollAttachment *)
              ScrollModule_getLoopScrollAttachment(*(ScrollModule **)pCVar13);
    LoopScrollAttachment_addButton(this_01,pSVar5,iVar18);
    puVar10 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x130));
    if (puVar10 == *(undefined8 **)(((unsigned char *)self) + 0x138)) {
      pvVar15 = *(void **)(((unsigned char *)self) + 0x128);
      sVar16 = (long)puVar10 - (long)pvVar15;
      uVar9 = ((long)sVar16 >> 3) * -0x5555555555555555 + 1;
      if (0xaaaaaaaaaaaaaaa < uVar9) {
                    /* try { // try from 0048a314 to 0048a31b has its CatchHandler @ 0048a32c */
                    /* WARNING: Subroutine does not return */
        lift_unreachable();
      }
      lVar12 = (long)*(undefined8 **)(((unsigned char *)self) + 0x138) - (long)pvVar15 >> 3;
      uVar19 = 0xaaaaaaaaaaaaaaa;
      if ((ulong)(lVar12 * -0x5555555555555555) < 0x555555555555555) {
        uVar11 = lVar12 * 0x5555555555555556;
        uVar19 = uVar9;
        if (uVar9 <= uVar11) {
          uVar19 = uVar11;
        }
        if (uVar19 != 0) goto LAB_0048a228;
        pvVar6 = (void *)0x0;
      }
      else {
LAB_0048a228:
        pvVar6 = (decltype(pvVar6))lift_new(uVar19 * 0x18);
      }
      puVar10 = (undefined8 *)((long)pvVar6 + ((long)sVar16 >> 3) * 8);
      *puVar10 = (undefined8)(pSVar5);
      *(undefined4 *)(puVar10 + 1) = 0;
      *(undefined1 *)((long)puVar10 + 0xc) = 0;
      *(undefined4 *)(puVar10 + 2) = 0xffffffff;
      *(undefined1 *)((long)puVar10 + 0xf) = (*((undefined1 *)((char *)frame_90 + 0x2)));
      *(ushort *)((long)puVar10 + 0xd) = (*((ushort *)((char *)frame_90 + 0x0)));
      if (0 < (long)sVar16) {
        memcpy((void *)((long)puVar10 - sVar16),pvVar15,sVar16);
      }
      *(void **)(((unsigned char *)self) + 0x128) = (void *)((long)puVar10 - sVar16);
      *(undefined8 **)(((unsigned char *)self) + 0x130) = puVar10 + 3;
      *(void **)(((unsigned char *)self) + 0x138) = (void *)((long)pvVar6 + uVar19 * 0x18);
      if (pvVar15 != (void *)0x0) {
        lift_delete(pvVar15);
      }
    }
    else {
      *puVar10 = (undefined8)(pSVar5);
      *(undefined4 *)(puVar10 + 1) = 0;
      *(undefined1 *)((long)puVar10 + 0xc) = 0;
      *(undefined4 *)(puVar10 + 2) = 0xffffffff;
      *(undefined1 *)((long)puVar10 + 0xf) = (*((undefined1 *)((char *)frame_90 + 0x2)));
      *(ushort *)((long)puVar10 + 0xd) = (*((ushort *)((char *)frame_90 + 0x0)));
      *(undefined8 **)(((unsigned char *)self) + 0x130) = puVar10 + 3;
    }
    iVar8 = iVar8 + 0x78;
    iVar18 = iVar18 + 1;
    if (iVar8 == 0x430) {
      *(undefined4 *)(((unsigned char *)self) + 0x228) = 0xffffffff;
                    /* try { // try from 0048a2ac to 0048a2bf has its CatchHandler @ 0048a364 */
      CMenuCampItemCreate_ChangeScreen(self,1,0);
      *(unsigned char *)((char *)((unsigned char *)self) + 0x230) = 0x0;
      *(undefined4 *)(((unsigned char *)self) + 0x108) = 0xffffffff;
      *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
      *(undefined8 *)(((unsigned char *)self) + 200) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0x10c) = 0x0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
      if (*(long *)(lVar3 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_CMenuCampItemCreate_CMenuCampItemCreate(0x3899dcUL, (void *)static_cast<void (*)(CMenuCampItemCreate *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampItemCreate_CMenuCampItemCreate));
