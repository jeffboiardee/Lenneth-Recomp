#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Init @ 0x435dd0

/* CDLCBoard_Init(void*, int, int, int) */

void __thiscall CDLCBoard_Init(CDLCBoard *self,void *param_1,int param_2,int param_3,int param_4)

{
  long lVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined *puVar5;
  Node *pNVar6;
  CSprSSBP *this_00;
  StInfoSSAE *this_01;
  CSSBPManager *this_02;
  int iVar7;
  long lVar8;
  long lVar9;
  undefined *puVar10;
  
  *(int *)(((unsigned char *)self) + 0x60) = param_4;
  pNVar6 = (Node *)ScrollModule_getClipNode((ScrollModule *)param_1);
  puVar5 = (decltype(puVar5))lift_load(&PTR_CMenuDLCPosTbl_00bc40b0, 0, 8);
  lVar8 = 0;
  iVar3 = *(int *)((*(unsigned char **)&PTR_CMenuDLCPosTbl_00bc40b0) + 0x5d8);
  iVar4 = *(int *)((*(unsigned char **)&PTR_CMenuDLCPosTbl_00bc40b0) + 0x5dc);
  puVar10 = (*(unsigned char **)&PTR_CMenuDLCPosTbl_00bc40b0) + 0x3a0;
  do {
    this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
    if (this_02 == (CSSBPManager *)0x0) {
      this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00435eb4 to 00435eb7 has its CatchHandler @ 0043603c */
      CSSBPManager_CSSBPManager(this_02);
      *(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8) = this_02;
    }
    this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(this_02,0);
    lVar1 = lVar8 + 3;
    this_01 = (StInfoSSAE *)
              CSprSSBP_CreateSSAE(this_00,*(char **)(puVar5 + lVar1 * 0x128 + 8),100,pNVar6);
    lVar9 = 0;
    *(StInfoSSAE **)(((unsigned char *)self) + lVar8 * 8 + 0x68) = this_01;
    do {
      if (*(char **)(puVar10 + lVar9) == (char *)0x0) break;
      CSprSSBP_StInfoSSAE_AddAnime(this_01,*(char **)(puVar10 + lVar9),0);
      lVar9 = lVar9 + 8;
    } while (lVar9 != 0x100);
    CSprSSBP_StInfoSSAE_ChangeAnime(this_01,1,false);
    CSprSSBP_StInfoSSAE_SetPos(this_01,(float)param_2,(float)param_3);
    CSprSSBP_StInfoSSAE_SetGroup(this_01,*(int *)(((unsigned char *)self) + 0x60));
    iVar7 = (int)lVar8;
    if (iVar7 == 2) {
      iVar7 = *(int *)(puVar5 + lVar1 * 0x128 + 0x18);
      iVar2 = *(int *)(puVar5 + lVar1 * 0x128 + 0x1c);
      if (iVar7 < 0) {
        iVar7 = iVar7 + 1;
      }
      if (iVar2 < 0) {
        iVar2 = iVar2 + 1;
      }
      CSprSSBP_StInfoSSAE_BindTouch(this_01,-(iVar7 >> 1),-(iVar2 >> 1),iVar7 >> 1,iVar2 >> 1);
    }
    else {
      if (iVar7 == 1) {
        CSprSSBP_StInfoSSAE_SetPos(this_01,(float)((param_2 - iVar3) + *(int *)(puVar5 + lVar1 * 0x128 + 0x10)),
                   (float)((param_3 - iVar4) + *(int *)(puVar5 + lVar1 * 0x128 + 0x14)));
        iVar7 = *(int *)(puVar5 + lVar1 * 0x128 + 0x18);
        iVar2 = *(int *)(puVar5 + lVar1 * 0x128 + 0x1c);
        if (iVar7 < 0) {
          iVar7 = iVar7 + 1;
        }
        if (iVar2 < 0) {
          iVar2 = iVar2 + 1;
        }
        CSprSSBP_StInfoSSAE_BindTouch(this_01,-(iVar7 >> 1),-(iVar2 >> 1),iVar7 >> 1,iVar2 >> 1);
        iVar7 = 0x2712;
      }
      else {
        if (iVar7 != 0) goto LAB_00435e7c;
        CSprSSBP_StInfoSSAE_SetPos(this_01,(float)((param_2 - iVar3) + *(int *)(puVar5 + lVar1 * 0x128 + 0x10)),
                   (float)((param_3 - iVar4) + *(int *)(puVar5 + lVar1 * 0x128 + 0x14)));
        iVar7 = *(int *)(puVar5 + lVar1 * 0x128 + 0x18);
        iVar2 = *(int *)(puVar5 + lVar1 * 0x128 + 0x1c);
        if (iVar7 < 0) {
          iVar7 = iVar7 + 1;
        }
        if (iVar2 < 0) {
          iVar2 = iVar2 + 1;
        }
        CSprSSBP_StInfoSSAE_BindTouch(this_01,-(iVar7 >> 1),-(iVar2 >> 1),iVar7 >> 1,iVar2 >> 1);
        iVar7 = 0x271b;
      }
      CSprSSBP_StInfoSSAE_SetPrio(this_01,iVar7);
    }
LAB_00435e7c:
    ScrollModule_addButton(param_1,this_01);
    lVar8 = lVar8 + 1;
    puVar10 = (undefined *)(puVar10 + 0x128);
    if (lVar8 == 3) {
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_CDLCBoard_Init(0x335dd0UL, (void *)static_cast<void (*)(CDLCBoard *, void *, int, int, int)>(&CDLCBoard_Init));
