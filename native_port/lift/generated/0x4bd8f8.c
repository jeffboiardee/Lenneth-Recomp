#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addLittleWindowUILine2 @ 0x4bd8f8

/* CommonDialog_addLittleWindowUILine2(char const*, char const*) */

void __thiscall CommonDialog_addLittleWindowUILine2(CommonDialog *self,char *param_1,char *param_2)

{
  long lVar1;
  undefined *puVar2;
  long iVar3;
  CSprSSBP *this_00;
  StInfoSSAE *this_01;
  undefined8 *puVar4;
  CSSBPManager *this_02;
  StInfoSSAE *local_58;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  long local_48;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  local_58 = (StInfoSSAE *)0x0;
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  uStack_50 = 0xffffffff;
  if (this_02 == (CSSBPManager *)0x0) {
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004bd950 to 004bd953 has its CatchHandler @ 004bdad0 */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar2 = this_02;
  }
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(this_02,5);
  this_01 = (StInfoSSAE *)
            CSprSSBP_CreateSSAE(this_00,"dlg_s_01",*(int *)(((unsigned char *)self) + 0x2e4) + 10,
                       *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
  local_58 = (StInfoSSAE *)(this_01);
  if (this_01 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_AddAnime(this_01,"01",0);
    iVar3 = (long)(uintptr_t)this_01;
    CSprSSBP_StInfoSSAE_SetString(iVar3,(char *)0x0,&DAT_00a3a3e5);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0x928),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0x978),7);
    CSprSSBP_StInfoSSAE_SetString(iVar3,(char *)0x1,param_1);
    CSprSSBP_StInfoSSAE_SetString(iVar3,(char *)0x2,param_2);
    CSprSSBP_StInfoSSAE_SetString(iVar3,(char *)0x3,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString(iVar3,(char *)0x4,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString(iVar3,(char *)0x5,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString(iVar3,(char *)0x6,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString(iVar3,(char *)0x7,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString(iVar3,(char *)0x8,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString(iVar3,(char *)0x9,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetPos(this_01,640.0,360.0);
    puVar4 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x2c0));
    if (puVar4 == *(undefined8 **)(((unsigned char *)self) + 0x2c8)) {
      lift_vector_push_back<CommonDialog_ADD_SSAE_DATA>((void
                  *)(((unsigned char *)self) + 0x2b8),(CommonDialog_ADD_SSAE_DATA *)&local_58);
    }
    else {
      puVar4[1] = (undefined8)(CONCAT44(uStack_4c,uStack_50));
      *puVar4 = (undefined8)(local_58);
      *(undefined8 **)(((unsigned char *)self) + 0x2c0) = puVar4 + 2;
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_addLittleWindowUILine2(0x3bd8f8UL, (void *)static_cast<void (*)(CommonDialog *, char *, char *)>(&CommonDialog_addLittleWindowUILine2));
