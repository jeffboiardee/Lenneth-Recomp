#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_00478ed8(...);
// CMenuCampItemUseWho @ 0x470d64

/* CMenuCampItemUseWho_CMenuCampItemUseWho(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampItemUseWho_CMenuCampItemUseWho(CMenuCampItemUseWho *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  void *pvVar1;
  undefined8 *puVar2;
  long lVar3;
  short *psVar4;
  undefined *puVar5;
  undefined4 uVar6;
  int iVar7;
  ScrollModule *this_00;
  undefined8 uVar8;
  Node *pNVar9;
  short sVar10;
  int iVar11;
  void
  *this_01;
  short *psVar12;
  StInfoSSAE *pSVar13;
  undefined8 uVar14;
  int iVar15;
  CSSBPManager *this_02;
  int iVar16;
  ulong *puVar17;
  CSprSSBP *pCVar18;
  ulong uVar19;
  float fVar20;
  float fVar21;
    alignas(8) unsigned char frame_180[0x18];
  undefined8 local_168;
  undefined4 local_160;
  undefined4 uStack_15c;
  uint uStack_158;
  float fStack_154;
  float local_150;
  char local_a7;
  StInfoSSAE *local_90 [2];
  long local_80;
  
  lVar3 = tpidr_el0;
  local_80 = *(long *)(lVar3 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc4420) + 0x10;
  this_01 = (void
             *)(((unsigned char *)self) + 0xf8);
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined8 *)this_01 = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x120) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x130) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x128) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x138) = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x27;
                    /* try { // try from 00470de4 to 00470dfb has its CatchHandler @ 00471c9c */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Item_Use_Who");
  this_00 = (ScrollModule *)(lift_new(0x108));
                    /* try { // try from 00470e00 to 00470e37 has its CatchHandler @ 00471c18 */
  ScrollModule_ScrollModule(this_00,640.0,465.0,0x271a,1218.0,455.0,(Node *)0x0);
  *(ScrollModule **)(((unsigned char *)self) + 0xb0) = this_00;
                    /* try { // try from 00470e3c to 00470e63 has its CatchHandler @ 00471c9c */
  ScrollModule_addScrollBar(this_00,0x271a,0.0);
  puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_02 == (CSSBPManager *)0x0) {
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00470e68 to 00470e6b has its CatchHandler @ 00471bfc */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar5 = this_02;
  }
                    /* try { // try from 00470e70 to 00470ea7 has its CatchHandler @ 00471c9c */
  uVar6 = (decltype(uVar6))CSSBPManager_CreateGroup(this_02);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar6;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),(StSSAETbl *)lift_load(&PTR_CMenuCampItemUseWhoPosTbl_00bc26e0, 0, 8),
             (StInfoSSAE **)(((unsigned char *)self) + 0x78),6,(void *)0x0,(StAutoBindOption *)0x0);
  if (*(StInfoSSAE **)(((unsigned char *)self) + 0x78) != (StInfoSSAE *)0x0) {
                    /* try { // try from 00470eb4 to 00470f4f has its CatchHandler @ 00471c64 */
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
  iVar11 = *(int *)(((unsigned char *)param_1) + 0x19c);
  *(int *)(((unsigned char *)self) + 0xe4) = iVar11;
                    /* try { // try from 00470f60 to 0047100f has its CatchHandler @ 00471c9c */
  uVar6 = (decltype(uVar6))CampDataBaseManager_getItemID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11 + 1);
  pSVar13 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(undefined4 *)(((unsigned char *)self) + 0xe8) = uVar6;
  *(StInfoSSAE **)(((unsigned char *)self) + 200) = pSVar13;
  fVar20 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar13,fVar20,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 200) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 200),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 200),0x2788);
  uVar6 = (decltype(uVar6))CampDataBaseManager_getItemNum(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0xe8));
  *(undefined4 *)(((unsigned char *)self) + 0xf0) = uVar6;
  *(StInfoSSAE **)(((unsigned char *)self) + 0xd0) = *(StInfoSSAE **)(((unsigned char *)self) + 0x88);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),0x2788);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xd0) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),1,false);
  uVar14 = *(undefined8 *)(((unsigned char *)self) + 0xd0);
  uVar8 = (decltype(uVar8))CampDataBaseManager_getItemName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0xe8));
  CSprSSBP_StInfoSSAE_SetString((int)uVar14,(char *)0x0,uVar8);
  uVar8 = *(undefined8 *)(((unsigned char *)self) + 0xd0);
                    /* try { // try from 00471018 to 0047102f has its CatchHandler @ 00471c3c */
  FUN_00478ed8(local_90);
  lift_string_lift_string
            ((lift_string *)
             ((StInfoSSAE **)((char *)frame_180 + 0x0)),(char *)local_90);
  pvVar1 = (void *)((ulong)((StInfoSSAE **)((char *)frame_180 + 0x0)) | 1);
  if (((ulong)(*((StInfoSSAE **)((char *)frame_180 + 0x0))) & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_180 + 0x10)));
  }
                    /* try { // try from 00471044 to 0047104f has its CatchHandler @ 00471c04 */
  CSprSSBP_StInfoSSAE_SetString((int)uVar8,(char *)0x1,pvVar1);
  if (((ulong)(*((StInfoSSAE **)((char *)frame_180 + 0x0))) & 1) != 0) {
    lift_delete((*((void **)((char *)frame_180 + 0x10))));
  }
                    /* try { // try from 004710a0 to 004711c7 has its CatchHandler @ 00471c9c */
  CSprSSBP_StInfoSSAE_SetOffsetUV(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0),"01_camp_equ_icon_swd",
             (float)*(int *)((*(unsigned char **)&PTR_animItemIconList_00bc3c48) + (ulong)*(byte *)PTR_ItemInitData_00bc3af0
                                         [(long)*(int *)(((unsigned char *)self) + 0xe8) * 0x20 + -1] * 8),
             (float)*(int *)((*(unsigned char **)&PTR_animItemIconList_00bc3c48) + (ulong)((uint)*(byte *)PTR_ItemInitData_00bc3af0
                                                [(long)*(int *)(((unsigned char *)self) + 0xe8) * 0x20 + -1] << 1 | 1)
                            * 4));
  *(undefined4 *)(((unsigned char *)self) + 0x140) = 1;
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),0x2788);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),0x2788);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x90),(char *)0x8,
             *(undefined8 *)lift_load(&PTR_CampLongTapMes2_2_00bc27e8, 0, 8));
  iVar11 = *(int *)(((unsigned char *)self) + 0xe8);
  *(undefined4 *)(((unsigned char *)self) + 0xe0) = 0;
  psVar4 = (short *)lift_load(&PTR_MagicStudyItemTable2_00bc4c30, 0, 8);
  if ((iVar11 - 6U < 2) || (iVar11 == 0x15d)) {
    *(undefined4 *)(((unsigned char *)self) + 0xe0) = 2;
    if (iVar11 == 0x15d) {
      *(undefined4 *)(((unsigned char *)self) + 0x140) = 1;
    }
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),2,false);
    iVar11 = *(int *)(((unsigned char *)self) + 0xe0);
    if (iVar11 == 0) goto LAB_004711a4;
LAB_00471138:
    if (iVar11 == 2) {
      pSVar13 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0xd0));
      CSprSSBP_StInfoSSAE_SetPos(pSVar13,*(float *)(((unsigned char *)pSVar13) + 0x48) + 54.0,*(float *)(((unsigned char *)pSVar13) + 0x4c));
      iVar11 = *(int *)(((unsigned char *)self) + 0xe0);
    }
    if (iVar11 != 1) {
      if (iVar11 == 2) {
        *(long *)(((unsigned char *)self) + 0xd8) = *(long *)(((unsigned char *)self) + 0xa0);
        *(undefined2 *)(*(long *)(((unsigned char *)self) + 0xa0) + 5) = 0x101;
                    /* try { // try from 00471708 to 00471713 has its CatchHandler @ 00471bf4 */
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xd8),1,false);
        iVar11 = 0;
        iVar15 = 0;
        iVar16 = 0;
        do {
                    /* try { // try from 0047175c to 00471763 has its CatchHandler @ 00471c44 */
          iVar7 = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11);
          if (iVar7 == 0) {
            (*((void **)((char *)frame_180 + 0x8))) = (void *)0x0;
            (*((void **)((char *)frame_180 + 0x10))) = (void *)0x0;
            local_168 = 0;
            pCVar18 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 00471838 to 0047189b has its CatchHandler @ 00471c80 */
            pNVar9 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xb0));
            (*((StInfoSSAE **)((char *)frame_180 + 0x0))) = (StInfoSSAE *)
                        CSprSSBP_CreateSSAE(pCVar18,"camp_data_chara_empty",0x2788,pNVar9);
            CSprSSBP_StInfoSSAE_AddAnime((*((StInfoSSAE **)((char *)frame_180 + 0x0))),"01",0);
            CSprSSBP_StInfoSSAE_SetGroup((*((StInfoSSAE **)((char *)frame_180 + 0x0))),*(int *)(((unsigned char *)self) + 0x60));
            fVar20 = (float)(iVar16 * 0x24b + 0x15a);
            fVar21 = (float)(iVar15 * 0xa6 + 0x146);
            CSprSSBP_StInfoSSAE_SetPos((*((StInfoSSAE **)((char *)frame_180 + 0x0))),fVar20,fVar21);
            uStack_158 = uStack_158 & 0xffffff00;
            uStack_15c = 0xffffffff;
            puVar17 = (ulong *)(*(ulong **)(((unsigned char *)self) + 0x100));
            fStack_154 = fVar20;
            local_150 = fVar21;
            if (puVar17 != *(ulong **)(((unsigned char *)self) + 0x108)) {
              *puVar17 = (ulong)(*((StInfoSSAE **)((char *)frame_180 + 0x0)));
                    /* try { // try from 004718c0 to 004718c7 has its CatchHandler @ 00471c00 */
              std::
              vector<CSprSSBP::StInfoSSAE*,std::allocator<CSprSSBP::StInfoSSAE*>>::vector
                        ((void
                          *)(puVar17 + 1),(void *)((void **)((char *)frame_180 + 0x8)));
              goto LAB_004718c8;
            }
                    /* try { // try from 004718fc to 00471907 has its CatchHandler @ 00471c80 */
            lift_vector_push_back<CMenuCampItemUseWho::CHARA_BUTTON>(this_01,(CHARA_BUTTON *)((StInfoSSAE **)((char *)frame_180 + 0x0)));
          }
          else {
            (*((void **)((char *)frame_180 + 0x8))) = (void *)0x0;
            (*((void **)((char *)frame_180 + 0x10))) = (void *)0x0;
            local_168 = 0;
            pCVar18 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 0047177c to 004717f3 has its CatchHandler @ 00471c84 */
            pNVar9 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xb0));
            (*((StInfoSSAE **)((char *)frame_180 + 0x0))) = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar18,"camp_data_chara",0x2788,pNVar9);
            CSprSSBP_StInfoSSAE_AddAnime((*((StInfoSSAE **)((char *)frame_180 + 0x0))),"01",0);
            CSprSSBP_StInfoSSAE_AddAnime((*((StInfoSSAE **)((char *)frame_180 + 0x0))),"02_dead",0);
            CSprSSBP_StInfoSSAE_SetGroup((*((StInfoSSAE **)((char *)frame_180 + 0x0))),*(int *)(((unsigned char *)self) + 0x60));
            fVar20 = (float)(iVar16 * 0x24b + 0x15a);
            fVar21 = (float)(iVar15 * 0xa6 + 0x146);
            CSprSSBP_StInfoSSAE_SetPos((*((StInfoSSAE **)((char *)frame_180 + 0x0))),fVar20,fVar21);
            uStack_158 = uStack_158 & 0xffffff00;
            uStack_15c = 0xffffffff;
            puVar17 = (ulong *)(*(ulong **)(((unsigned char *)self) + 0x100));
            fStack_154 = fVar20;
            local_150 = fVar21;
            if (puVar17 == *(ulong **)(((unsigned char *)self) + 0x108)) {
                    /* try { // try from 004718ec to 004718f7 has its CatchHandler @ 00471c84 */
              lift_vector_push_back<CMenuCampItemUseWho::CHARA_BUTTON>(this_01,(CHARA_BUTTON *)((StInfoSSAE **)((char *)frame_180 + 0x0)));
            }
            else {
              *puVar17 = (ulong)(*((StInfoSSAE **)((char *)frame_180 + 0x0)));
                    /* try { // try from 00471818 to 0047181f has its CatchHandler @ 00471c28 */
              std::
              vector<CSprSSBP::StInfoSSAE*,std::allocator<CSprSSBP::StInfoSSAE*>>::vector
                        ((void
                          *)(puVar17 + 1),(void *)((void **)((char *)frame_180 + 0x8)));
LAB_004718c8:
              *(float *)(puVar17 + 6) = local_150;
              puVar17[5] = CONCAT44(fStack_154,uStack_158);
              puVar17[4] = CONCAT44(uStack_15c,local_160);
              *(ulong **)(((unsigned char *)self) + 0x100) = puVar17 + 7;
            }
          }
          if ((*((void **)((char *)frame_180 + 0x8))) != (void *)0x0) {
            (*((void **)((char *)frame_180 + 0x10))) = (*((void **)((char *)frame_180 + 0x8)));
            lift_delete((*((void **)((char *)frame_180 + 0x8))));
          }
          iVar11 = iVar11 + 1;
          if (iVar16 < 1) {
            iVar16 = iVar16 + 1;
          }
          else {
            iVar15 = iVar15 + 1;
            iVar16 = 0;
          }
        } while (iVar11 != 4);
      }
      else if (iVar11 == 3) {
LAB_00471174:
        sVar10 = *psVar4;
        if (sVar10 != -1) {
          do {
            if (*(int *)(((unsigned char *)self) + 0xe8) == (int)sVar10) {
                    /* try { // try from 00471964 to 0047196b has its CatchHandler @ 00471bec */
              CampDataBaseManager_getMagicNotStudyPartyNum(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),(int)(intptr_t)psVar4[1],
                         (void *)(((unsigned char *)self) + 0x110));
              break;
            }
            sVar10 = psVar4[2];
            psVar4 = (short *)(psVar4 + 2);
          } while (sVar10 != -1);
        }
        if (*(long *)(((unsigned char *)self) + 0x118) != *(long *)(((unsigned char *)self) + 0x110)) {
          uVar19 = 0;
          iVar11 = 0;
          iVar15 = 0;
          do {
            (*((void **)((char *)frame_180 + 0x8))) = (void *)0x0;
            (*((void **)((char *)frame_180 + 0x10))) = (void *)0x0;
            local_168 = 0;
            pCVar18 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 004719d0 to 00471a73 has its CatchHandler @ 00471c88 */
            pNVar9 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xb0));
            (*((StInfoSSAE **)((char *)frame_180 + 0x0))) = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar18,"camp_btn_chara02",0x2788,pNVar9)
            ;
            CSprSSBP_StInfoSSAE_AddAnime((*((StInfoSSAE **)((char *)frame_180 + 0x0))),"01_wait",0);
            CSprSSBP_StInfoSSAE_AddAnime((*((StInfoSSAE **)((char *)frame_180 + 0x0))),"02_tap",0);
            CSprSSBP_StInfoSSAE_AddAnime((*((StInfoSSAE **)((char *)frame_180 + 0x0))),"03_none",0);
            CSprSSBP_StInfoSSAE_SetGroup((*((StInfoSSAE **)((char *)frame_180 + 0x0))),*(int *)(((unsigned char *)self) + 0x60));
            fVar20 = (float)(iVar15 * 0x24b + 0x15a);
            fVar21 = (float)(iVar11 * 0xa6 + 0x146);
            CSprSSBP_StInfoSSAE_SetPos((*((StInfoSSAE **)((char *)frame_180 + 0x0))),fVar20,fVar21);
            CSprSSBP_StInfoSSAE_BindTouch((*((StInfoSSAE **)((char *)frame_180 + 0x0))),-0x120,-0x4c,0x120,0x4c);
            uStack_158 = uStack_158 & 0xffffff00;
            uStack_15c = 0xffffffff;
            puVar17 = (ulong *)(*(ulong **)(((unsigned char *)self) + 0x100));
            fStack_154 = fVar20;
            local_150 = fVar21;
            if (puVar17 == *(ulong **)(((unsigned char *)self) + 0x108)) {
                    /* try { // try from 00471ac4 to 00471acf has its CatchHandler @ 00471c88 */
              lift_vector_push_back<CMenuCampItemUseWho::CHARA_BUTTON>(this_01,(CHARA_BUTTON *)((StInfoSSAE **)((char *)frame_180 + 0x0)));
            }
            else {
              *puVar17 = (ulong)(*((StInfoSSAE **)((char *)frame_180 + 0x0)));
                    /* try { // try from 00471a98 to 00471a9f has its CatchHandler @ 00471c24 */
              std::
              vector<CSprSSBP::StInfoSSAE*,std::allocator<CSprSSBP::StInfoSSAE*>>::vector
                        ((void
                          *)(puVar17 + 1),(void *)((void **)((char *)frame_180 + 0x8)));
              *(float *)(puVar17 + 6) = local_150;
              puVar17[5] = CONCAT44(fStack_154,uStack_158);
              puVar17[4] = CONCAT44(uStack_15c,local_160);
              *(ulong **)(((unsigned char *)self) + 0x100) = puVar17 + 7;
            }
            if ((uint)uVar19 < 4) {
              pCVar18 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 00471ae4 to 00471b5f has its CatchHandler @ 00471c60 */
              pNVar9 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xb0));
              ((unsigned char *)local_90)[0] = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar18,"camp_icon_pt",0x2789,pNVar9)
              ;
              CSprSSBP_StInfoSSAE_AddAnime(((unsigned char *)local_90)[0],"pt",0);
              CSprSSBP_StInfoSSAE_SetPos(((unsigned char *)local_90)[0],fStack_154,local_150);
              CSprSSBP_StInfoSSAE_SetGroup(((unsigned char *)local_90)[0],*(int *)(((unsigned char *)self) + 0x60));
              ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0xb0),((unsigned char *)local_90)[0]);
              puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x130));
              if (puVar2 == *(undefined8 **)(((unsigned char *)self) + 0x138)) {
                lift_vector_push_back<CMenuCampItemUseWho::CHARA_BUTTON_TAG>((void
                            *)(((unsigned char *)self) + 0x128),(CHARA_BUTTON_TAG *)local_90);
              }
              else {
                *puVar2 = (undefined8)(((unsigned char *)local_90)[0]);
                *(undefined8 **)(((unsigned char *)self) + 0x130) = puVar2 + 1;
              }
            }
            if (iVar15 < 1) {
              iVar15 = iVar15 + 1;
            }
            else {
              iVar11 = iVar11 + 1;
              iVar15 = 0;
            }
            if ((*((void **)((char *)frame_180 + 0x8))) != (void *)0x0) {
              (*((void **)((char *)frame_180 + 0x10))) = (*((void **)((char *)frame_180 + 0x8)));
              lift_delete((*((void **)((char *)frame_180 + 0x8))));
            }
            uVar19 = (ulong)((uint)uVar19 + 1);
          } while (uVar19 < (ulong)(*(long *)(((unsigned char *)self) + 0x118) - *(long *)(((unsigned char *)self) + 0x110) >> 2));
        }
      }
      goto LAB_00471b80;
    }
  }
  else {
LAB_004711a4:
    *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xa0) + 5) = 0;
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0),false);
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),1,false);
    iVar15 = *(int *)(((unsigned char *)self) + 0xe8);
    if (iVar15 < 0x14b) {
      if ((4 < iVar15 - 1U) && (iVar15 != 0xf6)) goto LAB_00471924;
    }
    else if (((0x12 < iVar15 - 0x1e6U) || ((1 << (ulong)(iVar15 - 0x1e6U & 0x1f) & 0x40003U) == 0))
            && ((iVar15 != 0x261 && (iVar15 != 0x14b)))) {
LAB_00471924:
      iVar11 = *(int *)(((unsigned char *)self) + 0xe0);
      if (iVar11 == 0) {
        *(undefined4 *)(((unsigned char *)self) + 0x140) = 0;
        sVar10 = *psVar4;
        if (sVar10 != -1) {
          psVar12 = (short *)(psVar4);
          do {
            psVar12 = (short *)(psVar12 + 2);
            if (iVar15 == sVar10) {
              *(undefined4 *)(((unsigned char *)self) + 0xe0) = 3;
              goto LAB_00471174;
            }
            sVar10 = *psVar12;
          } while (sVar10 != -1);
        }
        goto LAB_00471b80;
      }
      goto LAB_00471138;
    }
    *(undefined4 *)(((unsigned char *)self) + 0xe0) = 1;
    if (iVar15 < 0x1f8) {
      if (iVar15 == 0x14b) {
LAB_0047124c:
        *(undefined4 *)(((unsigned char *)self) + 0x140) = 0;
      }
      else if (iVar15 == 0x1e6) goto LAB_00471254;
    }
    else if (iVar15 == 0x1f8) {
LAB_00471254:
      *(undefined4 *)(((unsigned char *)self) + 0x140) = 2;
    }
    else if (iVar15 == 0x261) goto LAB_0047124c;
  }
  iVar11 = 0;
  iVar15 = 0;
  iVar16 = 0;
  do {
                    /* try { // try from 0047129c to 004712a3 has its CatchHandler @ 00471c94 */
    iVar7 = CampDataBaseManager_getPartyMemberID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11);
    if (iVar7 != 0) {
      (*((void **)((char *)frame_180 + 0x8))) = (void *)0x0;
      (*((void **)((char *)frame_180 + 0x10))) = (void *)0x0;
      local_168 = 0;
      if (*(int *)(((unsigned char *)self) + 0x140) == 0) {
        pCVar18 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
        pNVar9 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xb0));
        (*((StInfoSSAE **)((char *)frame_180 + 0x0))) = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar18,"camp_btn_chara02",0x2788,pNVar9);
      }
      else {
        pCVar18 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
        if (*(int *)(((unsigned char *)self) + 0x140) == 1) {
                    /* try { // try from 004712cc to 004713f7 has its CatchHandler @ 00471cac */
          pNVar9 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xb0));
          (*((StInfoSSAE **)((char *)frame_180 + 0x0))) = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar18,"camp_btn_chara03",0x2788,pNVar9);
        }
        else {
          pNVar9 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xb0));
          (*((StInfoSSAE **)((char *)frame_180 + 0x0))) = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar18,"camp_btn_chara04",0x2788,pNVar9);
        }
      }
      CSprSSBP_StInfoSSAE_AddAnime((*((StInfoSSAE **)((char *)frame_180 + 0x0))),"01_wait",0);
      CSprSSBP_StInfoSSAE_AddAnime((*((StInfoSSAE **)((char *)frame_180 + 0x0))),"02_tap",0);
      CSprSSBP_StInfoSSAE_AddAnime((*((StInfoSSAE **)((char *)frame_180 + 0x0))),"03_none",0);
      if (*(int *)(((unsigned char *)self) + 0x140) == 1) {
        CSprSSBP_StInfoSSAE_AddAnime((*((StInfoSSAE **)((char *)frame_180 + 0x0))),"04_wait_dead",0);
        CSprSSBP_StInfoSSAE_AddAnime((*((StInfoSSAE **)((char *)frame_180 + 0x0))),"05_tap_dead",0);
      }
      CSprSSBP_StInfoSSAE_SetGroup((*((StInfoSSAE **)((char *)frame_180 + 0x0))),*(int *)(((unsigned char *)self) + 0x60));
      fVar20 = (float)(iVar16 * 0x24b + 0x15a);
      fVar21 = (float)(iVar15 * 0xa6 + 0x146);
      CSprSSBP_StInfoSSAE_SetPos((*((StInfoSSAE **)((char *)frame_180 + 0x0))),fVar20,fVar21);
      CSprSSBP_StInfoSSAE_BindTouch((*((StInfoSSAE **)((char *)frame_180 + 0x0))),-0x120,-0x4c,0x120,0x4c);
      uStack_158 = uStack_158 & 0xffffff00;
      uStack_15c = 0xffffffff;
      puVar17 = (ulong *)(*(ulong **)(((unsigned char *)self) + 0x100));
      fStack_154 = fVar20;
      local_150 = fVar21;
      if (puVar17 == *(ulong **)(((unsigned char *)self) + 0x108)) {
                    /* try { // try from 00471440 to 0047144b has its CatchHandler @ 00471cac */
        lift_vector_push_back<CMenuCampItemUseWho::CHARA_BUTTON>(this_01,(CHARA_BUTTON *)((StInfoSSAE **)((char *)frame_180 + 0x0)));
      }
      else {
        *puVar17 = (ulong)(*((StInfoSSAE **)((char *)frame_180 + 0x0)));
                    /* try { // try from 0047141c to 00471423 has its CatchHandler @ 00471c6c */
        std::vector<CSprSSBP::StInfoSSAE*,std::allocator<CSprSSBP::StInfoSSAE*>>::
        vector((void *)
               (puVar17 + 1),(void *)((void **)((char *)frame_180 + 0x8)));
        *(float *)(puVar17 + 6) = local_150;
        puVar17[5] = CONCAT44(fStack_154,uStack_158);
        puVar17[4] = CONCAT44(uStack_15c,local_160);
        *(ulong **)(((unsigned char *)self) + 0x100) = puVar17 + 7;
      }
      pCVar18 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
                    /* try { // try from 00471458 to 004714cb has its CatchHandler @ 00471ca4 */
      pNVar9 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xb0));
      ((unsigned char *)local_90)[0] = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar18,"camp_icon_pt",0x2789,pNVar9);
      CSprSSBP_StInfoSSAE_AddAnime(((unsigned char *)local_90)[0],"pt",0);
      CSprSSBP_StInfoSSAE_SetPos(((unsigned char *)local_90)[0],fStack_154,local_150);
      CSprSSBP_StInfoSSAE_SetGroup(((unsigned char *)local_90)[0],*(int *)(((unsigned char *)self) + 0x60));
      ScrollModule_addButton(*(ScrollModule **)(((unsigned char *)self) + 0xb0),((unsigned char *)local_90)[0]);
      puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x130));
      if (puVar2 == *(undefined8 **)(((unsigned char *)self) + 0x138)) {
        lift_vector_push_back<CMenuCampItemUseWho::CHARA_BUTTON_TAG>((void
                    *)(((unsigned char *)self) + 0x128),(CHARA_BUTTON_TAG *)local_90);
      }
      else {
        *puVar2 = (undefined8)(((unsigned char *)local_90)[0]);
        *(undefined8 **)(((unsigned char *)self) + 0x130) = puVar2 + 1;
      }
      if (iVar16 < 1) {
        iVar16 = iVar16 + 1;
      }
      else {
        iVar15 = iVar15 + 1;
        iVar16 = 0;
      }
      if ((*((void **)((char *)frame_180 + 0x8))) != (void *)0x0) {
        (*((void **)((char *)frame_180 + 0x10))) = (*((void **)((char *)frame_180 + 0x8)));
        lift_delete((*((void **)((char *)frame_180 + 0x8))));
      }
    }
    iVar11 = iVar11 + 1;
  } while (iVar11 != 4);
  iVar11 = 1;
  do {
                    /* try { // try from 00471520 to 0047152b has its CatchHandler @ 00471c8c */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar11);
    if (local_a7 == '\x01') {
      (*((void **)((char *)frame_180 + 0x8))) = (void *)0x0;
      (*((void **)((char *)frame_180 + 0x10))) = (void *)0x0;
      local_168 = 0;
      if (*(int *)(((unsigned char *)self) + 0x140) == 0) {
        pCVar18 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
        pNVar9 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xb0));
        (*((StInfoSSAE **)((char *)frame_180 + 0x0))) = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar18,"camp_btn_chara02",0x2788,pNVar9);
      }
      else {
        pCVar18 = (CSprSSBP *)(*(CSprSSBP **)(*(long *)(((unsigned char *)self) + 0x70) + 0xe8));
        if (*(int *)(((unsigned char *)self) + 0x140) == 1) {
                    /* try { // try from 0047155c to 0047167f has its CatchHandler @ 00471ca8 */
          pNVar9 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xb0));
          (*((StInfoSSAE **)((char *)frame_180 + 0x0))) = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar18,"camp_btn_chara03",0x2788,pNVar9);
        }
        else {
          pNVar9 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(((unsigned char *)self) + 0xb0));
          (*((StInfoSSAE **)((char *)frame_180 + 0x0))) = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar18,"camp_btn_chara04",0x2788,pNVar9);
        }
      }
      CSprSSBP_StInfoSSAE_AddAnime((*((StInfoSSAE **)((char *)frame_180 + 0x0))),"01_wait",0);
      CSprSSBP_StInfoSSAE_AddAnime((*((StInfoSSAE **)((char *)frame_180 + 0x0))),"02_tap",0);
      CSprSSBP_StInfoSSAE_AddAnime((*((StInfoSSAE **)((char *)frame_180 + 0x0))),"03_none",0);
      if (*(int *)(((unsigned char *)self) + 0x140) == 1) {
        CSprSSBP_StInfoSSAE_AddAnime((*((StInfoSSAE **)((char *)frame_180 + 0x0))),"04_wait_dead",0);
        CSprSSBP_StInfoSSAE_AddAnime((*((StInfoSSAE **)((char *)frame_180 + 0x0))),"05_tap_dead",0);
      }
      CSprSSBP_StInfoSSAE_SetGroup((*((StInfoSSAE **)((char *)frame_180 + 0x0))),*(int *)(((unsigned char *)self) + 0x60));
      fVar20 = (float)(iVar16 * 0x24b + 0x15a);
      fVar21 = (float)(iVar15 * 0xa6 + 0x146);
      CSprSSBP_StInfoSSAE_SetPos((*((StInfoSSAE **)((char *)frame_180 + 0x0))),fVar20,fVar21);
      CSprSSBP_StInfoSSAE_BindTouch((*((StInfoSSAE **)((char *)frame_180 + 0x0))),-0x120,-0x4c,0x120,0x4c);
      uStack_158 = uStack_158 & 0xffffff00;
      uStack_15c = 0xffffffff;
      puVar17 = (ulong *)(*(ulong **)(((unsigned char *)self) + 0x100));
      fStack_154 = fVar20;
      local_150 = fVar21;
      if (puVar17 == *(ulong **)(((unsigned char *)self) + 0x108)) {
                    /* try { // try from 004716c8 to 004716d3 has its CatchHandler @ 00471ca8 */
        lift_vector_push_back<CMenuCampItemUseWho::CHARA_BUTTON>(this_01,(CHARA_BUTTON *)((StInfoSSAE **)((char *)frame_180 + 0x0)));
      }
      else {
        *puVar17 = (ulong)(*((StInfoSSAE **)((char *)frame_180 + 0x0)));
                    /* try { // try from 004716a4 to 004716ab has its CatchHandler @ 00471c4c */
        std::vector<CSprSSBP::StInfoSSAE*,std::allocator<CSprSSBP::StInfoSSAE*>>::
        vector((void *)
               (puVar17 + 1),(void *)((void **)((char *)frame_180 + 0x8)));
        *(float *)(puVar17 + 6) = local_150;
        puVar17[5] = CONCAT44(fStack_154,uStack_158);
        puVar17[4] = CONCAT44(uStack_15c,local_160);
        *(ulong **)(((unsigned char *)self) + 0x100) = puVar17 + 7;
      }
      if (iVar16 < 1) {
        iVar16 = iVar16 + 1;
      }
      else {
        iVar15 = iVar15 + 1;
        iVar16 = 0;
      }
      if ((*((void **)((char *)frame_180 + 0x8))) != (void *)0x0) {
        (*((void **)((char *)frame_180 + 0x10))) = (*((void **)((char *)frame_180 + 0x8)));
        lift_delete((*((void **)((char *)frame_180 + 0x8))));
      }
    }
    iVar11 = iVar11 + 1;
  } while (iVar11 != 0x1a);
LAB_00471b80:
                    /* try { // try from 00471b80 to 00471b87 has its CatchHandler @ 00471c9c */
  CMenuCampItemUseWho_InitScrollList(self);
  *(unsigned char *)((char *)((unsigned char *)self) + 0xc4) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xc0) = 0xffffffff;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  if (*(long *)(lVar3 + 0x28) != local_80) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCampItemUseWho_CMenuCampItemUseWho(0x370d64UL, (void *)static_cast<void (*)(CMenuCampItemUseWho *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampItemUseWho_CMenuCampItemUseWho));
