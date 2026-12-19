#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Init @ 0x4320c0

/* CDLCPropBoard_Init(void*, int, int, int) */

void __thiscall
CDLCPropBoard_Init(CDLCPropBoard *self,void *param_1,int param_2,int param_3,int param_4)

{
  long lVar1;
  int iVar2;
  int iVar3;
  undefined *puVar4;
  Node *pNVar5;
  CSprSSBP *this_00;
  StInfoSSAE *this_01;
  int iVar6;
  int iVar7;
  CSSBPManager *this_02;
  int iVar8;
  long lVar9;
  long lVar10;
  undefined *puVar11;
  undefined *puVar12;
  
  *(int *)(((unsigned char *)self) + 0x60) = param_4;
  pNVar5 = (Node *)ScrollModule_getClipNode((ScrollModule *)param_1);
  puVar4 = (decltype(puVar4))lift_load(&PTR_CMenuDLCPropPosTbl_00bc1a18, 0, 8);
  lVar9 = 0;
  iVar2 = *(int *)((*(unsigned char **)&PTR_CMenuDLCPropPosTbl_00bc1a18) + 0x5d8);
  iVar3 = *(int *)((*(unsigned char **)&PTR_CMenuDLCPropPosTbl_00bc1a18) + 0x5dc);
  puVar12 = (*(unsigned char **)&PTR_CMenuDLCPropPosTbl_00bc1a18) + 0x3a0;
  do {
    this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
    if (this_02 == (CSSBPManager *)0x0) {
      this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004321b4 to 004321b7 has its CatchHandler @ 004322e0 */
      CSSBPManager_CSSBPManager(this_02);
      *(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8) = this_02;
    }
    this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(this_02,0);
    lVar1 = lVar9 + 3;
    this_01 = (StInfoSSAE *)
              CSprSSBP_CreateSSAE(this_00,*(char **)(puVar4 + lVar1 * 0x128 + 8),0x2712,pNVar5);
    lVar10 = 0;
    *(StInfoSSAE **)(((unsigned char *)self) + lVar9 * 8 + 0x70) = this_01;
    do {
      if (*(char **)(puVar12 + lVar10) == (char *)0x0) break;
      CSprSSBP_StInfoSSAE_AddAnime(this_01,*(char **)(puVar12 + lVar10),0);
      lVar10 = lVar10 + 8;
    } while (lVar10 != 0x100);
    CSprSSBP_StInfoSSAE_SetPos(this_01,(float)param_2,(float)param_3);
    CSprSSBP_StInfoSSAE_SetGroup(this_01,*(int *)(((unsigned char *)self) + 0x60));
    iVar8 = (int)lVar9;
    if (iVar8 == 0) {
      puVar11 = (undefined *)(puVar4 + lVar1 * 0x128);
      iVar8 = *(int *)(puVar11 + 0x10);
      iVar6 = *(int *)(puVar11 + 0x14);
      iVar7 = param_2 - iVar2;
LAB_00432264:
      CSprSSBP_StInfoSSAE_SetPos(this_01,(float)(iVar7 + iVar8),(float)((param_3 - iVar3) + iVar6));
      iVar8 = *(int *)(puVar11 + 0x18);
      iVar6 = *(int *)(puVar11 + 0x1c);
      if (iVar8 < 0) {
        iVar8 = iVar8 + 1;
      }
      if (iVar6 < 0) {
        iVar6 = iVar6 + 1;
      }
      CSprSSBP_StInfoSSAE_BindTouch(this_01,-(iVar8 >> 1),-(iVar6 >> 1),iVar8 >> 1,iVar6 >> 1);
      CSprSSBP_StInfoSSAE_SetPrio(this_01,0x2720);
    }
    else if (iVar8 == 2) {
      CSprSSBP_StInfoSSAE_SetPrio(this_01,0x271b);
      iVar8 = *(int *)(puVar4 + lVar1 * 0x128 + 0x18);
      iVar6 = *(int *)(puVar4 + lVar1 * 0x128 + 0x1c);
      if (iVar8 < 0) {
        iVar8 = iVar8 + 1;
      }
      if (iVar6 < 0) {
        iVar6 = iVar6 + 1;
      }
      CSprSSBP_StInfoSSAE_BindTouch(this_01,-(iVar8 >> 1),-(iVar6 >> 1),iVar8 >> 1,iVar6 >> 1);
    }
    else if (iVar8 == 1) {
      puVar11 = (undefined *)(puVar4 + lVar1 * 0x128);
      iVar8 = *(int *)(puVar11 + 0x10);
      iVar6 = *(int *)(puVar11 + 0x14);
      iVar7 = (param_2 - iVar2) + 0x20;
      goto LAB_00432264;
    }
    ScrollModule_addButton(param_1,this_01);
    lVar9 = lVar9 + 1;
    puVar12 = (undefined *)(puVar12 + 0x128);
    if (lVar9 == 3) {
      return;
    }
  } while( true );
}


static lift_fn_register lift_reg_CDLCPropBoard_Init(0x3320c0UL, (void *)static_cast<void (*)(CDLCPropBoard *, void *, int, int, int)>(&CDLCPropBoard_Init));
