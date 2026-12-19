#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuSave @ 0x443fd0

/* CMenuSave_CMenuSave(bool) */

void __thiscall CMenuSave_CMenuSave(CMenuSave *self,bool param_1)

{
  unsigned char CVar1;
  long lVar2;
  undefined *puVar3;
  CSprSSBP *this_00;
  CommonDialog *this_01;
  int iVar4;
  CSSBPManager *this_02;
  StInfoSSAE *this_03;
  StSaveData *this_04;
  ulong uVar5;
  float fVar6;
  undefined8 uVar7;
  undefined8 local_a0;
  long local_98;
  
  lVar2 = tpidr_el0;
  local_98 = *(long *)(lVar2 + 0x28);
  CMemCardAccessBase_CMemCardAccessBase((CMemCardAccessBase *)self);
  puVar3 = (decltype(puVar3))lift_load(&PTR_vtable_00bc1740, 0, 8);
  ((unsigned char *)self)[0x317] = (unsigned char)param_1;
  *(undefined4 *)(((unsigned char *)self) + 0x6c) = 2;
  *(undefined **)self = puVar3 + 0x10;
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  local_a0 = (decltype(local_a0))lift_load(&DAT_009dd438, 0, 8);
  if (this_02 == (CSSBPManager *)0x0) {
                    /* try { // try from 0044404c to 00444053 has its CatchHandler @ 00444640 */
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00444058 to 0044405b has its CatchHandler @ 00444624 */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar3 = this_02;
  }
                    /* try { // try from 00444064 to 00444087 has its CatchHandler @ 00444640 */
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(this_02,*(int *)(((unsigned char *)self) + 0x170));
  CSprSSBP_AutoBindAnimationFromTbl(this_00,(StSSAETbl *)lift_load(&PTR_CMenuSavePosTbl_00bc5918, 0, 8),(StInfoSSAE **)(((unsigned char *)self) + 0xf8),10,
             (void *)0x0,(StAutoBindOption *)&local_a0);
  uVar5 = 0;
  uVar7 = (decltype(uVar7))NEON_fmov(0x41800000,4);
  *(undefined4 *)(((unsigned char *)self) + 0x70) = 0x1010101;
  do {
    this_03 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + uVar5 * 8 + 0xf8));
    if (this_03 != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetGroup(this_03,*(int *)(((unsigned char *)self) + 0x60));
      switch(uVar5 & 0xffffffff) {
      case 0:
        fVar6 = (float)CMenuBase_getBackButtonXPos((CMenuBase *)self);
        CSprSSBP_StInfoSSAE_SetPos(this_03,fVar6,40.0);
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(this_03,1,false);
        CSprSSBP_StInfoSSAE_SetPrio(this_03,0x2788);
        *(undefined2 *)(((unsigned char *)this_03) + 5) = 0x101;
        break;
      case 2:
        CSprSSBP_StInfoSSAE_SetDisp(this_03,false);
        CSprSSBP_StInfoSSAE_SetPrio(this_03,0x2788);
        break;
      case 3:
      case 4:
      case 5:
        if (((unsigned char *)self)[uVar5 + 0x6e] == (unsigned char)0x0) {
          CSprSSBP_StInfoSSAE_ChangeAnime(this_03,3,false);
          CSprSSBP_StInfoSSAE_Play(this_03,false);
        }
        else {
          CSprSSBP_StInfoSSAE_SetAutoButtonAnime(this_03,1,true);
          CSprSSBP_StInfoSSAE_SetKeyLock(this_03,true,false);
          ((unsigned char *)this_03)[0x30fc] = (unsigned char)0x1;
        }
        *(ulong *)(((unsigned char *)this_03) + 0x70) =
             CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)this_03) + 0x70))) +
                      lift_f32hi((uint64_t)(uVar7)),
                      lift_f32lo(*(undefined8 *)(((unsigned char *)this_03) + 0x70)) + lift_f32lo((uint64_t)(uVar7)));
        *(ulong *)(((unsigned char *)this_03) + 0x7c) =
             CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)this_03) + 0x7c))) + 0.0,
                      lift_f32lo(*(undefined8 *)(((unsigned char *)this_03) + 0x7c)) + 0.0);
                    /* try { // try from 004440e8 to 004442bb has its CatchHandler @ 00444648 */
        CSprSSBP_StInfoSSAE_SetPrio(this_03,0x2788);
        break;
      case 6:
        CSprSSBP_StInfoSSAE_SetAutoButtonAnime(this_03,1,false);
        *(undefined2 *)(((unsigned char *)this_03) + 5) = 0x101;
        CSprSSBP_StInfoSSAE_SetPrio(this_03,0x2788);
        break;
      case 7:
        CSprSSBP_StInfoSSAE_SetPrio(this_03,0x2788);
        break;
      case 8:
        FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x138) + 0x8d8),14.0);
        FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x138) + 0x928),12.0);
        FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x138) + 0x978),12.0);
        FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x138) + 0x9c8),12.0);
        FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x138) + 0xa18),12.0);
        FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x138) + 0xa68),12.0);
        FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x138) + 0xab8),12.0);
        FLabel_addPositionX(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x138) + 0xb08),12.0);
        FLabel_setScale(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x138) + 0xb58),1.2,1.2,false);
        FLabel_addPositionY(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x138) + 0xb58),1.0);
        CSprSSBP_StInfoSSAE_SetPrio(this_03,0x2788);
      }
    }
    puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc5e48, 0, 8);
    uVar5 = uVar5 + 1;
  } while (uVar5 != 10);
  iVar4 = *(int *)lift_load(&PTR_s_FinalLoadSlot_00bc11d8, 0, 8);
  if (iVar4 < 1) {
    this_04 = (StSaveData *)(*(StSaveData **)lift_load(&PTR_s_pInstance_00bc5e48, 0, 8));
    if (this_04 == (StSaveData *)0x0) {
                    /* try { // try from 004442e8 to 004442ef has its CatchHandler @ 0044463c */
      this_04 = (StSaveData *)(lift_new(0x594));
                    /* try { // try from 004442f4 to 004442f7 has its CatchHandler @ 00444620 */
      CVPSystemData_StSaveData_StSaveData(this_04);
      *(StSaveData **)puVar3 = this_04;
    }
    iVar4 = *(int *)(((unsigned char *)this_04) + 0x24);
    if (iVar4 < 2) {
      iVar4 = 1;
    }
  }
  CVar1 = ((unsigned char *)self)[0x70];
  if ((((unsigned char *)self) + 0x70)[iVar4] == (unsigned char)0x0) {
    if (CVar1 == (unsigned char)0x0) {
      if (((unsigned char *)self)[0x71] == (unsigned char)0x0) {
        if (((unsigned char *)self)[0x72] == (unsigned char)0x0) {
          iVar4 = 3;
          if (((unsigned char *)self)[0x73] == (unsigned char)0x0) {
            iVar4 = 1;
          }
          CVar1 = ((unsigned char *)self)[0x71];
          goto joined_r0x004445f4;
        }
        iVar4 = 2;
      }
      else {
        iVar4 = 1;
      }
      CVar1 = ((unsigned char *)self)[0x71];
      goto joined_r0x004445f4;
    }
LAB_004443f4:
    *(undefined4 *)(((unsigned char *)self) + 0x68) = 0;
    CSprSSBP_StInfoSSAE_SetKeyLock(*(StInfoSSAE **)(((unsigned char *)self) + 0x108),true,true);
    CSprSSBP_StInfoSSAE_SetFrame(*(StInfoSSAE **)(((unsigned char *)self) + 0x108),10);
    iVar4 = 0;
    if (((unsigned char *)self)[0x71] != (unsigned char)0x0) goto LAB_00444358;
LAB_00444450:
    CVar1 = ((unsigned char *)self)[0x72];
  }
  else {
    if (CVar1 != (unsigned char)0x0) {
      if (iVar4 == 0) goto LAB_004443f4;
                    /* try { // try from 00444328 to 004444bf has its CatchHandler @ 00444644 */
      CSprSSBP_StInfoSSAE_SetKeyLock(*(StInfoSSAE **)(((unsigned char *)self) + 0x108),false,false);
      CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x108),0,false);
      CSprSSBP_StInfoSSAE_SetFrame(*(StInfoSSAE **)(((unsigned char *)self) + 0x108),10);
    }
    CVar1 = ((unsigned char *)self)[0x71];
joined_r0x004445f4:
    if (CVar1 == (unsigned char)0x0) goto LAB_00444450;
LAB_00444358:
    if (iVar4 != 1) {
      CSprSSBP_StInfoSSAE_SetKeyLock(*(StInfoSSAE **)(((unsigned char *)self) + 0x110),false,false);
      CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x110),0,false);
      CSprSSBP_StInfoSSAE_SetFrame(*(StInfoSSAE **)(((unsigned char *)self) + 0x110),10);
      goto LAB_00444450;
    }
    *(undefined4 *)(((unsigned char *)self) + 0x68) = 1;
    CSprSSBP_StInfoSSAE_SetKeyLock(*(StInfoSSAE **)(((unsigned char *)self) + 0x110),true,true);
    CSprSSBP_StInfoSSAE_SetFrame(*(StInfoSSAE **)(((unsigned char *)self) + 0x110),10);
    iVar4 = 1;
    CVar1 = ((unsigned char *)self)[0x72];
  }
  if (CVar1 != (unsigned char)0x0) {
    if (iVar4 == 2) {
      *(undefined4 *)(((unsigned char *)self) + 0x68) = 2;
      CSprSSBP_StInfoSSAE_SetKeyLock(*(StInfoSSAE **)(((unsigned char *)self) + 0x118),true,true);
      CSprSSBP_StInfoSSAE_SetFrame(*(StInfoSSAE **)(((unsigned char *)self) + 0x118),10);
      iVar4 = 2;
      CVar1 = ((unsigned char *)self)[0x73];
      goto joined_r0x0044448c;
    }
    CSprSSBP_StInfoSSAE_SetKeyLock(*(StInfoSSAE **)(((unsigned char *)self) + 0x118),false,false);
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x118),0,false);
    CSprSSBP_StInfoSSAE_SetFrame(*(StInfoSSAE **)(((unsigned char *)self) + 0x118),10);
  }
  CVar1 = ((unsigned char *)self)[0x73];
joined_r0x0044448c:
  if (CVar1 != (unsigned char)0x0) {
    if (iVar4 == 3) {
      *(undefined4 *)(((unsigned char *)self) + 0x68) = 3;
      CSprSSBP_StInfoSSAE_SetKeyLock(*(StInfoSSAE **)(((unsigned char *)self) + 0x120),true,true);
      CSprSSBP_StInfoSSAE_SetFrame(*(StInfoSSAE **)(((unsigned char *)self) + 0x120),10);
    }
    else {
      CSprSSBP_StInfoSSAE_SetKeyLock(*(StInfoSSAE **)(((unsigned char *)self) + 0x120),false,false);
      CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x120),0,false);
      CSprSSBP_StInfoSSAE_SetFrame(*(StInfoSSAE **)(((unsigned char *)self) + 0x120),10);
    }
  }
  switch(*(undefined4 *)(((unsigned char *)self) + 0x68)) {
  case 0:
                    /* try { // try from 004444e4 to 004444ff has its CatchHandler @ 0044463c */
    CMemCardAccessBase_updateSlotCards((CMemCardAccessBase *)self,0);
    break;
  case 1:
    CMemCardAccessBase_updateSlotCards((CMemCardAccessBase *)self,1);
    break;
  case 2:
    CMemCardAccessBase_updateSlotCards((CMemCardAccessBase *)self,2);
    break;
  case 3:
    CMemCardAccessBase_updateSlotCards((CMemCardAccessBase *)self,3);
  }
  if (((unsigned char *)self)[0x317] != (unsigned char)0x0) {
    this_01 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 00444510 to 0044453f has its CatchHandler @ 00444628 */
    CommonDialog_CommonDialog(this_01,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,640.0,400.0,11000,false,
               (CommonDialogTextDispBase *)0x0,0);
    *(CommonDialog **)(((unsigned char *)self) + 0x328) = this_01;
                    /* try { // try from 00444558 to 004445cb has its CatchHandler @ 0044463c */
    CommonDialog_createMidLine6OkButton(this_01,*(char **)((*(unsigned char **)&PTR_StrSaveSlotName_00bc0600) + 0x38),
               *(char **)((*(unsigned char **)&PTR_StrSaveSlotName_00bc0600) + 0x40),
               *(char **)((*(unsigned char **)&PTR_StrSaveSlotName_00bc0600) + 0x48),
               *(char **)((*(unsigned char **)&PTR_StrSaveSlotName_00bc0600) + 0x50),
               *(char **)((*(unsigned char **)&PTR_StrSaveSlotName_00bc0600) + 0x58),
               *(char **)((*(unsigned char **)&PTR_StrSaveSlotName_00bc0600) + 0x60),0);
  }
  if (*(long *)(lVar2 + 0x28) != local_98) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuSave_CMenuSave(0x343fd0UL, (void *)static_cast<void (*)(CMenuSave *, bool)>(&CMenuSave_CMenuSave));
