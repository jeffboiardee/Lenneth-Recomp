#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// CMenuCampCharaStateCapa @ 0x465e20

/* CMenuCampCharaStateCapa_CMenuCampCharaStateCapa(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampCharaStateCapa_CMenuCampCharaStateCapa(CMenuCampCharaStateCapa *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  ulong uVar1;
  int *piVar2;
  long lVar3;
  undefined *puVar4;
  undefined4 uVar5;
  ScrollModule *this_00;
  Node *pNVar6;
  StInfoSSAE *this_01;
  void *pvVar7;
  undefined8 *puVar8;
  CMenuCampCharaStateCapa *pCVar9;
  long lVar10;
  ulong uVar11;
  StInfoSSAE *pSVar12;
  CSprSSBP *pCVar13;
  CSSBPManager *this_02;
  undefined8 *puVar14;
  void *this_03;
  ulong uVar15;
  void *__src;
  size_t __n;
  long lVar16;
  int iVar17;
  ulong uVar18;
  float fVar19;
  int local_170 [54];
  char local_97;
  long local_80;
  
  lVar3 = tpidr_el0;
  local_80 = *(long *)(lVar3 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar4 = (decltype(puVar4))lift_load(&PTR_vtable_00bc09b8, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined **)self = puVar4 + 0x10;
  pCVar9 = (CMenuCampCharaStateCapa *)(((unsigned char *)self) + 0xb0);
  *(undefined8 *)pCVar9 = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xd8) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xdc) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 0xe0) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xe4) = 0x0;
  this_03 = (void *)(((unsigned char *)self) + 0xe8);
  *(undefined8 *)this_03 = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x128) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x33;
                    /* try { // try from 00465ea4 to 00465ebb has its CatchHandler @ 004665d0 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Chara_State_Capa");
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 00465ec0 to 00465ef3 has its CatchHandler @ 004665ac */
  ScrollModule_ScrollModule(this_00,640.0,467.0,0x2788,1150.0,444.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 0x118) = this_00;
                    /* try { // try from 00465ef8 to 00465f1f has its CatchHandler @ 004665d0 */
  ScrollModule_addScrollBar(this_00,0x2788,-4.0);
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_02 == (CSSBPManager *)0x0) {
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00465f24 to 00465f27 has its CatchHandler @ 004665a8 */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar4 = this_02;
  }
                    /* try { // try from 00465f2c to 00465f6b has its CatchHandler @ 004665d0 */
  uVar5 = (decltype(uVar5))CSSBPManager_CreateGroup(this_02);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar5;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),(StSSAETbl *)lift_load(&PTR_CMenuCampCharaStateCapaPosTbl_00bc41f0, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),7,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 00465f78 to 0046602f has its CatchHandler @ 004665cc */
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
  pSVar12 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StInfoSSAE **)(((unsigned char *)self) + 0x110) = pSVar12;
                    /* try { // try from 00466038 to 00466107 has its CatchHandler @ 004665d0 */
  fVar19 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar12,fVar19,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x110) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x110),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x110),0x2788);
  *(StInfoSSAE **)(((unsigned char *)self) + 200) = *(StInfoSSAE **)(((unsigned char *)self) + 0x90);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0xc);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 200) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 200),3,false);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 200),2,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 200),0x2788);
  *(StInfoSSAE **)(((unsigned char *)self) + 0xd0) = *(StInfoSSAE **)(((unsigned char *)self) + 0x88);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0xc);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xd0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),1,false);
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),0,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),0x2788);
                    /* try { // try from 0046610c to 004661eb has its CatchHandler @ 004665c4 */
  local_170[0] = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),0);
  if (local_170[0] != 0) {
    piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0xf0));
    if (piVar2 == *(int **)(((unsigned char *)self) + 0xf8)) {
      lift_vector_push_back<int>(this_03,local_170);
    }
    else {
      *piVar2 = local_170[0];
      *(int **)(((unsigned char *)self) + 0xf0) = piVar2 + 1;
    }
  }
  local_170[0] = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),1);
  if (local_170[0] != 0) {
    piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0xf0));
    if (piVar2 == *(int **)(((unsigned char *)self) + 0xf8)) {
      lift_vector_push_back<int>(this_03,local_170);
    }
    else {
      *piVar2 = local_170[0];
      *(int **)(((unsigned char *)self) + 0xf0) = piVar2 + 1;
    }
  }
  local_170[0] = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),2);
  if (local_170[0] != 0) {
    piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0xf0));
    if (piVar2 == *(int **)(((unsigned char *)self) + 0xf8)) {
      lift_vector_push_back<int>(this_03,local_170);
    }
    else {
      *piVar2 = local_170[0];
      *(int **)(((unsigned char *)self) + 0xf0) = piVar2 + 1;
    }
  }
  local_170[0] = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),3);
  if (local_170[0] != 0) {
    piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0xf0));
    if (piVar2 != *(int **)(((unsigned char *)self) + 0xf8)) {
      *piVar2 = local_170[0];
      *(int **)(((unsigned char *)self) + 0xf0) = piVar2 + 1;
      iVar17 = 1;
      goto LAB_00466208;
    }
    lift_vector_push_back<int>(this_03,local_170);
  }
  iVar17 = 1;
LAB_00466208:
  do {
                    /* try { // try from 0046620c to 00466217 has its CatchHandler @ 004665d4 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar17);
    if (local_97 == '\x01') {
      piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0xf0));
      local_170[0] = iVar17;
      if (piVar2 < *(int **)(((unsigned char *)self) + 0xf8)) {
        *piVar2 = iVar17;
        *(int **)(((unsigned char *)self) + 0xf0) = piVar2 + 1;
      }
      else {
                    /* try { // try from 00466234 to 0046623f has its CatchHandler @ 004665c8 */
        lift_vector_push_back<int>(this_03,local_170);
      }
    }
    iVar17 = iVar17 + 1;
  } while (iVar17 != 0x1a);
  uVar5 = *(undefined4 *)(((unsigned char *)param_1) + 0x1a4);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x100) = *(StInfoSSAE **)(((unsigned char *)self) + 0x98);
  *(undefined4 *)(((unsigned char *)self) + 0x108) = uVar5;
                    /* try { // try from 00466258 to 00466273 has its CatchHandler @ 004665d0 */
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),0x277b);
  FLabel_addPosition(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x100) + 0x8d8),-14.0,3.0);
  lVar16 = 0;
  uVar18 = 0;
  do {
    pCVar13 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8));
                    /* try { // try from 00466294 to 00466453 has its CatchHandler @ 004665d8 */
    pNVar6 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0x118));
    pSVar12 = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar13,"camp_char_value",10,pNVar6);
    CSprSSBP_StInfoSSAE_AddAnime(pSVar12,"01",0);
    iVar17 = (int)uVar18;
    CSprSSBP_StInfoSSAE_SetPos(pSVar12,640.5,(float)iVar17 * 92.0 + 283.5);
    CSprSSBP_StInfoSSAE_SetPrio(pSVar12,2);
    CSprSSBP_StInfoSSAE_SetGroup(pSVar12,*(int *)(((unsigned char *)self) + 0x60));
    pCVar13 = (CSprSSBP *)(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8));
    pNVar6 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0x118));
    this_01 = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar13,"camp_btn_sts_char",10,pNVar6);
    CSprSSBP_StInfoSSAE_AddAnime(this_01,"01_wait",0);
    CSprSSBP_StInfoSSAE_AddAnime(this_01,"02_tap",0);
    CSprSSBP_StInfoSSAE_AddAnime(this_01,"03_none",0);
    CSprSSBP_StInfoSSAE_SetPos(this_01,190.5,(float)iVar17 * 92.0 + 284.5);
    CSprSSBP_StInfoSSAE_BindTouch(this_01,-0x6f,-0x23,0x6f,0x23);
    CSprSSBP_StInfoSSAE_SetPrio(this_01,3);
    CSprSSBP_StInfoSSAE_SetGroup(this_01,*(int *)(((unsigned char *)self) + 0x60));
    puVar8 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xb8));
    if (puVar8 == *(undefined8 **)(((unsigned char *)self) + 0xc0)) {
      __src = *(void **)pCVar9;
      __n = (long)puVar8 - (long)__src;
      uVar1 = ((long)__n >> 3) * -0x5555555555555555 + 1;
      if (0xaaaaaaaaaaaaaaa < uVar1) {
                    /* WARNING: Subroutine does not return */
        lift_unreachable();
      }
      lVar10 = (long)*(undefined8 **)(((unsigned char *)self) + 0xc0) - (long)__src >> 3;
      uVar15 = 0xaaaaaaaaaaaaaaa;
      if ((ulong)(lVar10 * -0x5555555555555555) < 0x555555555555555) {
        uVar11 = lVar10 * 0x5555555555555556;
        uVar15 = uVar1;
        if (uVar1 <= uVar11) {
          uVar15 = uVar11;
        }
        if (uVar15 != 0) goto LAB_00466448;
        pvVar7 = (void *)0x0;
      }
      else {
LAB_00466448:
        pvVar7 = (decltype(pvVar7))lift_new(uVar15 * 0x18);
      }
      puVar8 = (undefined8 *)((long)pvVar7 + ((long)__n >> 3) * 8);
      *puVar8 = (undefined8)(this_01);
      puVar8[1] = (undefined8)(pSVar12);
      puVar14 = (undefined8 *)(puVar8 + 3);
      *(int *)(puVar8 + 2) = iVar17;
      if (0 < (long)__n) {
        memcpy((void *)((long)puVar8 - __n),__src,__n);
      }
      *(void **)(((unsigned char *)self) + 0xb0) = (void *)((long)puVar8 - __n);
      *(undefined8 **)(((unsigned char *)self) + 0xb8) = puVar14;
      *(void **)(((unsigned char *)self) + 0xc0) = (void *)((long)pvVar7 + uVar15 * 0x18);
      if (__src != (void *)0x0) {
        lift_delete(__src);
        puVar14 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0xb8));
      }
    }
    else {
      *puVar8 = (undefined8)(this_01);
      puVar8[1] = (undefined8)(pSVar12);
      puVar14 = (undefined8 *)(puVar8 + 3);
      *(int *)(puVar8 + 2) = iVar17;
      *(undefined8 **)(((unsigned char *)self) + 0xb8) = puVar14;
    }
    if ((ulong)(((long)puVar14 - *(long *)pCVar9 >> 3) * -0x5555555555555555) <= uVar18) {
                    /* try { // try from 00466588 to 0046659f has its CatchHandler @ 004665a4 */
                    /* WARNING: Subroutine does not return */
      FUN_003ea158("vector");
    }
                    /* try { // try from 004664c4 to 004664ef has its CatchHandler @ 004665d8 */
    ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0x118),*(StInfoSSAE **)(*(long *)((unsigned char *)pCVar9) + lVar16));
    if ((ulong)((*(long *)(((unsigned char *)self) + 0xb8) - *(long *)(((unsigned char *)self) + 0xb0) >> 3) * -0x5555555555555555) <=
        uVar18) {
                    /* WARNING: Subroutine does not return */
      FUN_003ea158("vector");
    }
    ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0x118),
               *(StInfoSSAE **)(*(long *)(((unsigned char *)self) + 0xb0) + lVar16 + 8));
    uVar18 = uVar18 + 1;
    lVar16 = lVar16 + 0x18;
    if (uVar18 == 8) {
                    /* try { // try from 00466518 to 0046654f has its CatchHandler @ 004665d0 */
      CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),*(int *)(((unsigned char *)self) + 0x108) + -1,false);
      CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),false);
      CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0x2779);
      CMenuCampCharaStateCapa_UpdateString(self,true);
      *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
      if (*(long *)(lVar3 + 0x28) != local_80) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_CMenuCampCharaStateCapa_CMenuCampCharaStateCapa(0x365e20UL, (void *)static_cast<void (*)(CMenuCampCharaStateCapa *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampCharaStateCapa_CMenuCampCharaStateCapa));
