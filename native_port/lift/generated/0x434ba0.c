#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// AdjustItemInfo @ 0x434ba0

/* CDLCPropBoard_AdjustItemInfo(StDLCInfo*, void*) */

void __thiscall CDLCPropBoard_AdjustItemInfo(CDLCPropBoard *self,StDLCInfo *param_1,void *param_2)

{
  int iVar1;
  undefined *puVar2;
  bool bVar3;
  StDLCInfo *pSVar4;
  CDLCPropBoard *pCVar5;
  
  pCVar5 = (CDLCPropBoard *)(((unsigned char *)self) + 0x70);
  if (param_1 == (StDLCInfo *)0x0) {
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)pCVar5,false);
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),false);
    bVar3 = false;
    pCVar5 = (CDLCPropBoard *)(((unsigned char *)self) + 0x80);
  }
  else {
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)pCVar5,true);
    ScrollModule_addButton(param_2,*(StInfoSSAE **)(((unsigned char *)self) + 0x70));
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),true);
    ScrollModule_addButton(param_2,*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),true);
    ScrollModule_addButton(param_2,*(StInfoSSAE **)(((unsigned char *)self) + 0x80));
    iVar1 = *(int *)param_1;
    if (((byte)((unsigned char *)param_1)[0x20] & 1) == 0) {
      pSVar4 = (StDLCInfo *)(((unsigned char *)param_1) + 0x21);
    }
    else {
      pSVar4 = (StDLCInfo *)(*(StDLCInfo **)(((unsigned char *)param_1) + 0x30));
    }
    CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x80),(char *)0x0,"%s",pSVar4);
    puVar2 = (decltype(puVar2))lift_load(&PTR_ShopTblItem_00bc16e0, 0, 8);
    CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x80),(char *)0x1,"%s",
               *(undefined8 *)((*(unsigned char **)&PTR_ShopTblItem_00bc16e0) + ((long)iVar1 + -1) * 0x28 + 8));
    CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x80),(char *)0x2,"%s",
               *(undefined8 *)(puVar2 + ((long)iVar1 + -1) * 0x28 + 0x10));
    if (*(int *)(((unsigned char *)param_1) + 0x50) == 0) {
      CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),1,false);
      *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x70) + 5) = 0x101;
      CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),true);
      CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),false);
      CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),0,false);
      CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),true);
      CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),false);
      if (((byte)((unsigned char *)param_1)[0x58] & 1) == 0) {
        pSVar4 = (StDLCInfo *)(((unsigned char *)param_1) + 0x59);
      }
      else {
        pSVar4 = (StDLCInfo *)(*(StDLCInfo **)(((unsigned char *)param_1) + 0x68));
      }
      CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x70),(char *)0x0,"%s",pSVar4);
      bVar3 = true;
    }
    else {
      CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),2,false);
      *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x70) + 5) = 0;
      CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),true);
      CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),1,false);
      CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x80),true);
      CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x70),(char *)0x0,&DAT_00a3a3e5);
      bVar3 = false;
    }
  }
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)pCVar5,bVar3);
  return;
}


static lift_fn_register lift_reg_CDLCPropBoard_AdjustItemInfo(0x334ba0UL, (void *)static_cast<void (*)(CDLCPropBoard *, StDLCInfo *, void *)>(&CDLCPropBoard_AdjustItemInfo));
