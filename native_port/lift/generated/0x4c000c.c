#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createLittleLine1CloseButton @ 0x4c000c

/* CommonDialog_createLittleLine1CloseButton(char const*, int) */

void __thiscall
CommonDialog_createLittleLine1CloseButton(CommonDialog *self,char *param_1,int param_2)

{
  long lVar1;
  undefined8 uVar2;
  undefined *puVar3;
  long iVar4;
  CSprSSBP *this_00;
  StInfoSSAE *this_01;
  undefined8 *puVar5;
  CSSBPManager *this_02;
  StInfoSSAE *local_58;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  CommonDialog_createBackGround(self);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x48), *(long **)(((unsigned char *)self) + 0x260),1);
  uVar2 = (decltype(uVar2))lift_load(&DAT_009e8670, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = lift_load(&DAT_009e8668, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar2;
  if (320.0 < *(float *)(((unsigned char *)self) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x34) = *(float *)(((unsigned char *)self) + 0x38) + 1.0;
  }
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  local_58 = (StInfoSSAE *)0x0;
  uStack_50 = 0xffffffff;
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_02 == (CSSBPManager *)0x0) {
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c00b4 to 004c00b7 has its CatchHandler @ 004c0208 */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar3 = this_02;
  }
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(this_02,5);
  this_01 = (StInfoSSAE *)
            CSprSSBP_CreateSSAE(this_00,"dlg_s_04",*(int *)(((unsigned char *)self) + 0x2e4) + 10,
                       *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
  local_58 = (StInfoSSAE *)(this_01);
  if (this_01 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_AddAnime(this_01,"04",0);
    iVar4 = (long)(uintptr_t)this_01;
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x0,param_1);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0x8d8),7);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x1,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x2,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x3,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x4,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x5,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetPos(this_01,640.0,360.0);
    puVar5 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x2c0));
    if (puVar5 == *(undefined8 **)(((unsigned char *)self) + 0x2c8)) {
      lift_vector_push_back<CommonDialog_ADD_SSAE_DATA>((void
                  *)(((unsigned char *)self) + 0x2b8),(CommonDialog_ADD_SSAE_DATA *)&local_58);
    }
    else {
      puVar5[1] = (undefined8)(CONCAT44(uStack_4c,uStack_50));
      *puVar5 = (undefined8)(local_58);
      *(undefined8 **)(((unsigned char *)self) + 0x2c0) = puVar5 + 2;
    }
    CommonDialog_addCustomCnaselButton(self,param_2,872.0,234.0);
    *(int *)(((unsigned char *)self) + 0x254) = param_2;
  }
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_createLittleLine1CloseButton(0x3c000cUL, (void *)static_cast<void (*)(CommonDialog *, char *, int)>(&CommonDialog_createLittleLine1CloseButton));
