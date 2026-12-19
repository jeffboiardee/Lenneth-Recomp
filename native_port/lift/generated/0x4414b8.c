#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004437ec(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8) LIFT_C_LABEL("FUN_004437ec");
// InitSprite @ 0x4414b8

/* CChrSlot_InitSprite(int, int, int, int, int) */

void __thiscall
CChrSlot_InitSprite(CChrSlot *self,int param_1,int param_2,int param_3,int param_4,int param_5)

{
  void *pvVar1;
  long lVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  CSprSSBP *pCVar6;
  StInfoSSAE *pSVar7;
  CSSBPManager *pCVar8;
  float fVar9;
  float fVar10;
  float fVar11;
    alignas(8) unsigned char frame_d0[0x18];
  undefined8 local_b8;
  undefined4 local_b0;
  undefined8 local_ac;
  undefined4 local_a4;
  undefined8 local_a0;
  undefined4 local_98;
  undefined8 local_94;
  undefined4 local_8c;
  char acStack_88 [16];
  long local_78;
  
  puVar3 = (decltype(puVar3))lift_load(&PTR_CMemCardAccessBasePosTbl_00bc2780, 0, 8);
  lVar2 = tpidr_el0;
  local_78 = *(long *)(lVar2 + 0x28);
  *(int *)(((unsigned char *)self) + 0x2c) = param_1;
  local_b0 = 0;
  local_a4 = 0;
  local_b8 = NEON_scvtf(*(undefined8 *)(puVar3 + 0x828),4);
  local_ac = NEON_scvtf(*(undefined8 *)(puVar3 + 0x950),4);
  local_98 = 0;
  local_a0 = NEON_scvtf(*(undefined8 *)(puVar3 + 0xa78),4);
  local_8c = 0;
  local_94 = NEON_scvtf(*(undefined8 *)(puVar3 + 0xba0),4);
  fVar9 = *(float *)(acStack_88 + (long)*(int *)(((unsigned char *)self) + 0x28) * 0xc + -0x30);
  fVar10 = *(float *)(acStack_88 + (long)*(int *)(((unsigned char *)self) + 0x28) * 0xc + -0x2c);
  *(float *)self = fVar9;
  *(float *)(((unsigned char *)self) + 4) = fVar10;
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  pCVar8 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (pCVar8 == (CSSBPManager *)0x0) {
    pCVar8 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0044157c to 0044157f has its CatchHandler @ 0044180c */
    CSSBPManager_CSSBPManager(pCVar8);
    *(CSSBPManager **)puVar4 = pCVar8;
    param_1 = *(int *)(((unsigned char *)self) + 0x2c);
  }
  pCVar6 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar8,param_1);
  pSVar7 = (StInfoSSAE *)
           CSprSSBP_CreateSSAE(pCVar6,*(char **)(puVar3 + (long)*(int *)(((unsigned char *)self) + 0x28) * 0x128 + 0x820),0x2788
                      ,(Node *)0x0);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x18) = pSVar7;
  CSprSSBP_StInfoSSAE_AddAnime(pSVar7,*(char **)(puVar3 + (long)*(int *)(((unsigned char *)self) + 0x28) * 0x128 + 0x840),0);
  CSprSSBP_StInfoSSAE_AddAnime(pSVar7,*(char **)(puVar3 + (long)*(int *)(((unsigned char *)self) + 0x28) * 0x128 + 0x848),0);
  CSprSSBP_StInfoSSAE_SetGroup(pSVar7,*(int *)(((unsigned char *)self) + 0x30));
  CSprSSBP_StInfoSSAE_BindTouch(pSVar7,-0x100,-0x40,0x100,0x40);
  *(undefined2 *)(((unsigned char *)pSVar7) + 5) = 0x101;
  iVar5 = (int)(intptr_t)pSVar7;
  if (param_2 == 0) {
    CSprSSBP_StInfoSSAE_SetString(iVar5,(char *)0x0,"Autosave");
  }
  else {
    CSprSSBP_StInfoSSAE_SetString(iVar5,(char *)0x0,"Save%d",(ulong)(uint)param_2);
  }
  FUN_004437ec(acStack_88,0x10,"%d",param_4);
  lift_string_lift_string(((lift_string *)frame_d0),acStack_88);
  pvVar1 = (void *)((ulong)((lift_string *)frame_d0) | 1);
  if (((byte)((unsigned char *)frame_d0)[0] & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_d0 + 0x10)));
  }
                    /* try { // try from 0044167c to 00441687 has its CatchHandler @ 0044181c */
  CSprSSBP_StInfoSSAE_SetString(iVar5,(char *)0x1,pvVar1);
  if (((byte)((unsigned char *)frame_d0)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_d0 + 0x10))));
  }
  FUN_004437ec(acStack_88,0x10,"%d",param_5);
  lift_string_lift_string(((lift_string *)frame_d0),acStack_88);
  pvVar1 = (void *)((ulong)((lift_string *)frame_d0) | 1);
  if (((byte)((unsigned char *)frame_d0)[0] & 1) != 0) {
    pvVar1 = (*((void **)((char *)frame_d0 + 0x10)));
  }
                    /* try { // try from 004416cc to 004416d7 has its CatchHandler @ 00441818 */
  CSprSSBP_StInfoSSAE_SetString(iVar5,(char *)0x2,pvVar1);
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  fVar11 = (float)(int)fVar9;
  fVar9 = (float)(int)fVar10;
  if (((byte)((unsigned char *)frame_d0)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_d0 + 0x10))));
  }
  CSprSSBP_StInfoSSAE_SetPos(pSVar7,fVar11,fVar9);
  CSprSSBP_StInfoSSAE_SetOffsetUV(pSVar7,"camp_btn_chara",0.0,(float)(param_3 * 0x90));
  pCVar8 = (CSSBPManager *)(*(CSSBPManager **)puVar3);
  if (pCVar8 == (CSSBPManager *)0x0) {
    pCVar8 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00441744 to 00441747 has its CatchHandler @ 00441800 */
    CSSBPManager_CSSBPManager(pCVar8);
    *(CSSBPManager **)puVar3 = pCVar8;
  }
  pCVar6 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar8,*(int *)(((unsigned char *)self) + 0x2c));
  pSVar7 = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar6,"camp_data_chara_empty",0x2788,(Node *)0x0);
  *(StInfoSSAE **)(((unsigned char *)self) + 0x20) = pSVar7;
  CSprSSBP_StInfoSSAE_AddAnime(pSVar7,"01",0);
  CSprSSBP_StInfoSSAE_SetGroup(pSVar7,*(int *)(((unsigned char *)self) + 0x30));
  CSprSSBP_StInfoSSAE_BindTouch(pSVar7,-0x100,-0x40,0x100,0x40);
  *(undefined2 *)(((unsigned char *)pSVar7) + 5) = 0x101;
  CSprSSBP_StInfoSSAE_SetPos(pSVar7,fVar11,fVar9);
  CChrSlot_updateDisp(self);
  if (*(long *)(lVar2 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CChrSlot_InitSprite(0x3414b8UL, (void *)static_cast<void (*)(CChrSlot *, int, int, int, int, int)>(&CChrSlot_InitSprite));
