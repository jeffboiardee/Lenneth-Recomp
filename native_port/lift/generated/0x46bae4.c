#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuCampItemUseWhoChange @ 0x46bae4

/* CMenuCampItemUseWhoChange_CMenuCampItemUseWhoChange(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampItemUseWhoChange_CMenuCampItemUseWhoChange(CMenuCampItemUseWhoChange *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  CMenuCampItemUseWhoChange *pCVar1;
  undefined8 *puVar2;
  int iVar3;
  byte bVar4;
  long lVar5;
  undefined *puVar6;
  undefined4 uVar7;
  StInfoSSAE *pSVar8;
  undefined8 uVar9;
  uint uVar10;
  CSSBPManager *this_00;
  long lVar11;
  float fVar12;
  StInfoSSAE *local_170;
  uint uStack_168;
  undefined4 uStack_164;
  byte local_c0 [80];
  long local_70;
  
  lVar5 = tpidr_el0;
  local_70 = *(long *)(lVar5 + 0x28);
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar6 = (decltype(puVar6))lift_load(&PTR_vtable_00bc51f8, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x108) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x100) = 0;
  *(undefined **)self = puVar6 + 0x10;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x28;
                    /* try { // try from 0046bb40 to 0046bb67 has its CatchHandler @ 0046bdd0 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Item_Use_Who_Change");
  puVar6 = (decltype(puVar6))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_00 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_00 == (CSSBPManager *)0x0) {
    this_00 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0046bb6c to 0046bb6f has its CatchHandler @ 0046bdb4 */
    CSSBPManager_CSSBPManager(this_00);
    *(CSSBPManager **)puVar6 = this_00;
  }
                    /* try { // try from 0046bb74 to 0046bbb7 has its CatchHandler @ 0046bdd0 */
  uVar7 = (decltype(uVar7))CSSBPManager_CreateGroup(this_00);
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x60) = uVar7;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  CSprSSBP_AutoBindAnimationFromTbl(*(CSprSSBP **)(((unsigned char *)param_1) + 0xe8),
             (StSSAETbl *)lift_load(&PTR_CMenuCampItemUseWhoChangePosTbl_00bc4758, 0, 8),(StInfoSSAE **)(((unsigned char *)self) + 0x78),
             0xf,(void *)0x0,(StAutoBindOption *)0x0);
  lVar11 = 0;
  pCVar1 = (CMenuCampItemUseWhoChange *)(((unsigned char *)self) + 0x78);
  pSVar8 = (StInfoSSAE *)(*(StInfoSSAE **)pCVar1);
  while( true ) {
    if (pSVar8 != (StInfoSSAE *)0x0) {
                    /* try { // try from 0046bbdc to 0046bbef has its CatchHandler @ 0046bdd8 */
      CSprSSBP_StInfoSSAE_SetPrio(pSVar8,0x2711);
      CSprSSBP_StInfoSSAE_SetGroup(*(StInfoSSAE **)(((unsigned char *)pCVar1) + lVar11),*(int *)(((unsigned char *)self) + 0x60));
    }
    lVar11 = lVar11 + 8;
    if (lVar11 == 0x78) break;
    pSVar8 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)pCVar1) + lVar11));
  }
                    /* try { // try from 0046bbf8 to 0046bc93 has its CatchHandler @ 0046bdd0 */
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xe0),0x2779);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0xd8),0x277b);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0xd8),(char *)0x8,
             *(undefined8 *)lift_load(&PTR_CampLongTapMes3_00bc18c0, 0, 8));
  iVar3 = *(int *)(((unsigned char *)param_1) + 0x19c);
  *(int *)(((unsigned char *)self) + 0x120) = iVar3;
  uVar7 = (decltype(uVar7))CampDataBaseManager_getItemID(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),iVar3 + 1);
  *(undefined4 *)(((unsigned char *)self) + 0x11c) = uVar7;
  *(undefined4 *)(((unsigned char *)self) + 0x118) = *(undefined4 *)(((unsigned char *)param_1) + 0x1a4);
  pSVar8 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(undefined4 *)(((unsigned char *)self) + 0x128) = *(undefined4 *)(((unsigned char *)param_1) + 0x1a0);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x130) = pSVar8;
  fVar12 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
  CSprSSBP_StInfoSSAE_SetPos(pSVar8,fVar12,40.0);
  *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x130) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x130),1,false);
  CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)(((unsigned char *)self) + 0x130),0x2788);
  lVar11 = 0;
  do {
                    /* try { // try from 0046bccc to 0046bcd3 has its CatchHandler @ 0046bdd4 */
    CampDataBaseManager_getCharaInfo(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),*(int *)(((unsigned char *)self) + 0x118))
    ;
    local_170 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + lVar11 * 8 + 0x88));
    bVar4 = local_c0[lVar11];
    *(undefined2 *)(((unsigned char *)local_170) + 5) = 0x101;
                    /* try { // try from 0046bcec to 0046bd3f has its CatchHandler @ 0046bddc */
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(local_170,1,false);
    pSVar8 = (StInfoSSAE *)(local_170);
    uVar10 = (uint)bVar4;
    uVar9 = (decltype(uVar9))CampDataBaseManager_getMagicName(*(CampDataBaseManager **)(((unsigned char *)self) + 0x68),uVar10);
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar8,(char *)0x0,uVar9);
    CSprSSBP_StInfoSSAE_SetPrio(local_170,0x2788);
    uStack_164 = (undefined4)lVar11;
    puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x108));
    uStack_168 = uVar10;
    if (puVar2 == *(undefined8 **)(((unsigned char *)self) + 0x110)) {
      lift_vector_push_back<CMenuCampItemUseWhoChange::MAGIC_BUTTON>((void
                  *)(((unsigned char *)self) + 0x100),(MAGIC_BUTTON *)&local_170);
    }
    else {
      puVar2[1] = (undefined8)(CONCAT44(uStack_164,uVar10));
      *puVar2 = (undefined8)(local_170);
      *(undefined8 **)(((unsigned char *)self) + 0x108) = puVar2 + 2;
    }
    lVar11 = lVar11 + 1;
  } while (lVar11 != 10);
                    /* try { // try from 0046bd50 to 0046bd63 has its CatchHandler @ 0046bdcc */
  CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0xe0),*(int *)(((unsigned char *)self) + 0x118) + -1,false)
  ;
  CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0xe0),false);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x138) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0xf0) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x13c) = 0xffffffff;
  *(undefined4 *)(((unsigned char *)self) + 0xf8) = 0xffffffff;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  if (*(long *)(lVar5 + 0x28) != local_70) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCampItemUseWhoChange_CMenuCampItemUseWhoChange(0x36bae4UL, (void *)static_cast<void (*)(CMenuCampItemUseWhoChange *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampItemUseWhoChange_CMenuCampItemUseWhoChange));
