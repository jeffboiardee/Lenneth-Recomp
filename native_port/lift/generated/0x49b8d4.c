#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0049d9c8(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8) LIFT_C_LABEL("FUN_0049d9c8");
// changeScene @ 0x49b8d4

/* CMenuCampMain_changeScene(CMenuCampMain::SCENE_STATE, CMenuCampMain::SCENE_STATE) */

void __thiscall CMenuCampMain_changeScene(CMenuCampMain *self,int param_2,int param_3)

{
  void *pvVar1;
  int iVar2;
  long lVar3;
  long *plVar4;
  undefined *puVar5;
  ulong uVar6;
  CMenuCampRest *this_00;
  CMenuCampCharaStateExp *this_01;
  char *pcVar7;
  long lVar8;
  long lVar9;
  CVPDataBase *pCVar10;
  undefined8 uVar11;
  CMenuManager *this_02;
  CSSBPManager *pCVar12;
  lift_vreg auVar13;
    alignas(8) unsigned char frame_80[0x18];
  char acStack_68 [16];
  long local_58;
  
  lVar3 = tpidr_el0;
  local_58 = *(long *)(lVar3 + 0x28);
  iVar2 = *(int *)(((unsigned char *)self) + 0x120);
  if (iVar2 == 1) {
    *(undefined4 *)(((unsigned char *)self) + 0x120) = 2;
    *(int *)(((unsigned char *)self) + 0xfc) = param_2;
    plVar4 = (long *)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  }
  else if (*(int *)(((unsigned char *)self) + (long)iVar2 * 4 + 0xf0) == param_2) {
    *(int *)(((unsigned char *)self) + 0x120) = iVar2 + -1;
    plVar4 = (long *)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  }
  else {
    *(int *)(((unsigned char *)self) + 0x120) = iVar2 + 1;
    *(int *)(((unsigned char *)self) + (long)iVar2 * 4 + 0xf8) = param_2;
    plVar4 = (long *)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  }
  *(uint64_t *)&PTR_s_pInstance_00bc0c98 = (uint64_t)((undefined *)plVar4);
  if (param_2 == 1) {
    pCVar10 = (CVPDataBase *)*plVar4;
    if (pCVar10 == (CVPDataBase *)0x0) {
      pCVar10 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0049b940 to 0049b943 has its CatchHandler @ 0049c098 */
      CVPDataBase_CVPDataBase(pCVar10);
      *plVar4 = (long)pCVar10;
    }
    CVPDataBase_setShowCampDotChara(pCVar10,false);
    uVar11 = *(undefined8 *)(((unsigned char *)self) + 0x130);
    auVar13 = CampDataBaseManager_getNowPriod(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    FUN_0049d9c8(acStack_68,LIFT_LANE(auVar13, 8, 8),"%d",LIFT_LANE(auVar13, 0, 8) & 0xffffffff);
    lift_string_lift_string(((lift_string *)frame_80),acStack_68);
    pvVar1 = (void *)((ulong)((lift_string *)frame_80) | 1);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_80 + 0x10)));
    }
                    /* try { // try from 0049b998 to 0049b9a3 has its CatchHandler @ 0049c0a8 */
    CSprSSBP_StInfoSSAE_SetString((int)uVar11,(char *)0x1,pvVar1);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_80 + 0x10))));
    }
    uVar11 = *(undefined8 *)(((unsigned char *)self) + 0x130);
    auVar13 = CampDataBaseManager_getPriodMax(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    FUN_0049d9c8(acStack_68,LIFT_LANE(auVar13, 8, 8),"%d",LIFT_LANE(auVar13, 0, 8) & 0xffffffff);
    lift_string_lift_string(((lift_string *)frame_80),acStack_68);
    pvVar1 = (void *)((ulong)((lift_string *)frame_80) | 1);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_80 + 0x10)));
    }
                    /* try { // try from 0049b9f8 to 0049ba03 has its CatchHandler @ 0049c0a4 */
    CSprSSBP_StInfoSSAE_SetString((int)uVar11,(char *)0x2,pvVar1);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_80 + 0x10))));
    }
    CMenuBase_SetActiveWindow((CMenuBase *)self,*(int *)(((unsigned char *)self) + 8));
    *(unsigned char *)((char *)((unsigned char *)self) + 0x1b8) = 0x1;
    puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc3e28, 0, 8);
    this_02 = (CMenuManager *)(*(CMenuManager **)lift_load(&PTR_s_pInstance_00bc3e28, 0, 8));
    if (this_02 == (CMenuManager *)0x0) {
      this_02 = (CMenuManager *)(lift_new(0x58));
                    /* try { // try from 0049ba44 to 0049ba47 has its CatchHandler @ 0049c094 */
      CMenuManager_CMenuManager(this_02);
      *(CMenuManager **)puVar5 = this_02;
    }
    ((unsigned char *)this_02)[0x36] = (unsigned char)0x1;
    pCVar10 = (CVPDataBase *)*plVar4;
    if (pCVar10 == (CVPDataBase *)0x0) {
      pCVar10 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0049ba64 to 0049ba67 has its CatchHandler @ 0049c090 */
      CVPDataBase_CVPDataBase(pCVar10);
      *plVar4 = (long)pCVar10;
    }
    uVar6 = (decltype(uVar6))CVPDataBase_getGoTitleInCampFlag(pCVar10);
    puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
    if ((uVar6 & 1) == 0) {
      pCVar12 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
      if (pCVar12 == (CSSBPManager *)0x0) {
        pCVar12 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0049bb38 to 0049bb3b has its CatchHandler @ 0049c080 */
        CSSBPManager_CSSBPManager(pCVar12);
        *(CSSBPManager **)puVar5 = pCVar12;
      }
      ((unsigned char *)pCVar12)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x0;
    }
    else {
      if (*(float *)(((unsigned char *)self) + 0x50) == 0.0) {
        *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3dcccccd;
      }
      *(unsigned char *)((char *)((unsigned char *)self) + 0x4c) = 0x0;
    }
    if (param_3 == 0xc) {
      CMenuCampMain_changeMainSceneShow(self,true);
    }
    goto LAB_0049bfdc;
  }
  lVar8 = *(long *)(((unsigned char *)self) + 0xf0);
  pcVar7 = (char *)(lVar8 + 8);
  if (*pcVar7 == '\0') {
    lVar8 = 0;
LAB_0049bba4:
    *pcVar7 = '\x01';
  }
  else {
    pcVar7 = (char *)(lVar8 + 0x18);
    if (*pcVar7 == '\0') {
      lVar8 = 1;
      goto LAB_0049bba4;
    }
    pcVar7 = (char *)(lVar8 + 0x28);
    if (*pcVar7 == '\0') {
      lVar8 = 2;
      goto LAB_0049bba4;
    }
    pcVar7 = (char *)(lVar8 + 0x38);
    if (*pcVar7 == '\0') {
      lVar8 = 3;
      goto LAB_0049bba4;
    }
    pcVar7 = (char *)(lVar8 + 0x48);
    if (*pcVar7 == '\0') {
      lVar8 = 4;
      goto LAB_0049bba4;
    }
    lVar8 = 0;
  }
  switch(param_2) {
  case 2:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0xe0));
                    /* try { // try from 0049bd78 to 0049bd7f has its CatchHandler @ 0049c048 */
    CMenuCampItem_CMenuCampItem((CMenuCampItem *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 3:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x1c0));
                    /* try { // try from 0049bd94 to 0049bd9b has its CatchHandler @ 0049c044 */
    CMenuCampItemUse_CMenuCampItemUse((CMenuCampItemUse *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 4:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x148));
                    /* try { // try from 0049bc1c to 0049bc23 has its CatchHandler @ 0049c078 */
    CMenuCampItemUseWho_CMenuCampItemUseWho((CMenuCampItemUseWho *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 5:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x148));
                    /* try { // try from 0049bdb0 to 0049bdb7 has its CatchHandler @ 0049c040 */
    CMenuCampItemUseWhoChange_CMenuCampItemUseWhoChange((CMenuCampItemUseWhoChange *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 6:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x1e0));
                    /* try { // try from 0049bdcc to 0049bdd3 has its CatchHandler @ 0049c03c */
    CMenuCampItemMp_CMenuCampItemMp((CMenuCampItemMp *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 7:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x1f0));
                    /* try { // try from 0049bc38 to 0049bc3f has its CatchHandler @ 0049c074 */
    CMenuCampItemAtomic_CMenuCampItemAtomic((CMenuCampItemAtomic *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 8:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x238));
                    /* try { // try from 0049bde8 to 0049bdef has its CatchHandler @ 0049c038 */
    CMenuCampItemCreate_CMenuCampItemCreate((CMenuCampItemCreate *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 9:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x158));
                    /* try { // try from 0049be04 to 0049be0b has its CatchHandler @ 0049c034 */
    CMenuCampParty_CMenuCampParty((CMenuCampParty *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 10:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x108));
                    /* try { // try from 0049be20 to 0049be27 has its CatchHandler @ 0049c030 */
    CMenuCampPartyChange_CMenuCampPartyChange((CMenuCampPartyChange *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 0xb:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0xf8));
                    /* try { // try from 0049be3c to 0049be43 has its CatchHandler @ 0049c02c */
    CMenuCampGod_CMenuCampGod((CMenuCampGod *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 0xc:
    this_00 = (CMenuCampRest *)(lift_new(0x88));
                    /* try { // try from 0049bc54 to 0049bc5b has its CatchHandler @ 0049c070 */
    CMenuCampRest_CMenuCampRest(this_00,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    *(CMenuCampRest **)(*(long *)(((unsigned char *)self) + 0xf0) + lVar8 * 0x10) = this_00;
    goto LAB_0049bf48;
  case 0xd:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0xa8));
                    /* try { // try from 0049bc7c to 0049bc83 has its CatchHandler @ 0049c06c */
    CMenuCampData_CMenuCampData((CMenuCampData *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 0xe:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x80));
                    /* try { // try from 0049bc98 to 0049bc9f has its CatchHandler @ 0049c068 */
    CMenuCampDataSave_CMenuCampDataSave((CMenuCampDataSave *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 0xf:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x80));
                    /* try { // try from 0049bcb4 to 0049bcbb has its CatchHandler @ 0049c064 */
    CMenuCampDataLoad_CMenuCampDataLoad((CMenuCampDataLoad *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 0x10:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x90));
                    /* try { // try from 0049be58 to 0049be5f has its CatchHandler @ 0049c028 */
    CMenuCampOption_CMenuCampOption((CMenuCampOption *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  default:
    goto switchD_0049bbcc_caseD_11;
  case 0x15:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0xd0));
                    /* try { // try from 0049be74 to 0049be7b has its CatchHandler @ 0049c024 */
    CMenuCampCharaList_CMenuCampCharaList((CMenuCampCharaList *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 0x16:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x1b0));
                    /* try { // try from 0049be90 to 0049be97 has its CatchHandler @ 0049c020 */
    CMenuCampCharaState_CMenuCampCharaState((CMenuCampCharaState *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 0x17:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x1a8));
                    /* try { // try from 0049beac to 0049beb3 has its CatchHandler @ 0049c01c */
    CMenuCampCharaStateSkill_CMenuCampCharaStateSkill((CMenuCampCharaStateSkill *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 0x18:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0xf8));
                    /* try { // try from 0049bc00 to 0049bc07 has its CatchHandler @ 0049c07c */
    CMenuCampCharaStateSkillChange_CMenuCampCharaStateSkillChange((CMenuCampCharaStateSkillChange *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0)
              );
    break;
  case 0x19:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0xe8));
                    /* try { // try from 0049bcd0 to 0049bcd7 has its CatchHandler @ 0049c060 */
    CMenuCampCharaStateSkillSelect_CMenuCampCharaStateSkillSelect((CMenuCampCharaStateSkillSelect *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0)
              );
    break;
  case 0x1a:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x110));
                    /* try { // try from 0049bee4 to 0049beeb has its CatchHandler @ 0049c014 */
    CMenuCampCharaStateSkillGet_CMenuCampCharaStateSkillGet((CMenuCampCharaStateSkillGet *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 0x1b:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0xf8));
                    /* try { // try from 0049bcec to 0049bcf3 has its CatchHandler @ 0049c05c */
    CMenuCampCharaStateSkillAuto_CMenuCampCharaStateSkillAuto((CMenuCampCharaStateSkillAuto *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 0x1c:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x130));
                    /* try { // try from 0049bd08 to 0049bd0f has its CatchHandler @ 0049c058 */
    CMenuCampCharaStateCapa_CMenuCampCharaStateCapa((CMenuCampCharaStateCapa *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 0x1d:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x200));
                    /* try { // try from 0049bd24 to 0049bd2b has its CatchHandler @ 0049c054 */
    CMenuCampCharaStateAbi_CMenuCampCharaStateAbi((CMenuCampCharaStateAbi *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 0x1e:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0xe8));
                    /* try { // try from 0049bec8 to 0049becf has its CatchHandler @ 0049c018 */
    CMenuCampCharaStateAbiAttack_CMenuCampCharaStateAbiAttack((CMenuCampCharaStateAbiAttack *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 0x1f:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x120));
                    /* try { // try from 0049bd40 to 0049bd47 has its CatchHandler @ 0049c050 */
    CMenuCampCharaStateAbiMagic_CMenuCampCharaStateAbiMagic((CMenuCampCharaStateAbiMagic *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 0x20:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x1a8));
                    /* try { // try from 0049bf00 to 0049bf07 has its CatchHandler @ 0049c010 */
    CMenuCampCharaStateEqu_CMenuCampCharaStateEqu((CMenuCampCharaStateEqu *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 0x21:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x170));
                    /* try { // try from 0049bf1c to 0049bf23 has its CatchHandler @ 0049c00c */
    CMenuCampCharaStateEquChange_CMenuCampCharaStateEquChange((CMenuCampCharaStateEquChange *)this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 0x22:
    this_01 = (CMenuCampCharaStateExp *)(lift_new(0x208));
                    /* try { // try from 0049bd5c to 0049bd63 has its CatchHandler @ 0049c04c */
    CMenuCampCharaStateExp_CMenuCampCharaStateExp(this_01,self,*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    break;
  case 0x23:
  case 0x24:
    if (*(float *)(((unsigned char *)self) + 0x50) == 0.0) {
      *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3dcccccd;
    }
    *(unsigned char *)((char *)((unsigned char *)self) + 0x4c) = 0x0;
    goto LAB_0049bfdc;
  }
  *(CMenuCampCharaStateExp **)(*(long *)(((unsigned char *)self) + 0xf0) + lVar8 * 0x10) = this_01;
switchD_0049bbcc_caseD_11:
  if (((unsigned char *)self)[0x1b9] != (unsigned char)0x0) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0x1b9) = 0x0;
    CMenuCampMain_changeMainSceneShow(self,false);
  }
LAB_0049bf48:
  *(unsigned char *)((char *)((unsigned char *)self) + 0x1b8) = 0x0;
  lVar9 = *(long *)(*(long *)(((unsigned char *)self) + 0xf0) + lVar8 * 0x10);
  *(undefined4 *)(lVar9 + 0x54) = 0;
  if (*(float *)(lVar9 + 0x50) == 1.0) {
    *(undefined4 *)(lVar9 + 0x50) = 0x3f666666;
  }
  *(undefined1 *)(lVar9 + 0x4c) = 1;
  CMenuBase_SetActiveWindow((CMenuBase *)self,*(int *)(*(long *)(*(long *)(((unsigned char *)self) + 0xf0) + lVar8 * 0x10) + 8));
  puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar12 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar12 == (CSSBPManager *)0x0) {
    pCVar12 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0049bfb0 to 0049bfb3 has its CatchHandler @ 0049c084 */
    CSSBPManager_CSSBPManager(pCVar12);
    *(CSSBPManager **)puVar5 = pCVar12;
  }
  ((unsigned char *)pCVar12)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x1;
LAB_0049bfdc:
  if (*(long *)(lVar3 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCampMain_changeScene(0x39b8d4UL, (void *)static_cast<void (*)(CMenuCampMain *, int, int)>(&CMenuCampMain_changeScene));
