#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createEquDecExLine3 @ 0x4c5b60

/* CommonDialog_createEquDecExLine3(char const*, char const*, char const*, char const*, char
   const*, char const*, int, int) */

void __thiscall
CommonDialog_createEquDecExLine3(CommonDialog *self,char *param_1,char *param_2,char *param_3,char *param_4,char *param_5,
          char *param_6,int param_7,int param_8)

{
  long lVar1;
  undefined8 uVar2;
  undefined *puVar3;
  long iVar4;
  CSprSSBP *this_00;
  StInfoSSAE *this_01;
  undefined8 *puVar5;
  CSSBPManager *this_02;
  StInfoSSAE *local_78;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  long local_68;
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  CommonDialog_createBackGround(self);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x48), *(long **)(((unsigned char *)self) + 0x260),1);
  uVar2 = (decltype(uVar2))lift_load(&DAT_009e86c8, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = lift_load(&DAT_009e8668, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar2;
  if (399.0 < *(float *)(((unsigned char *)self) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x34) = *(float *)(((unsigned char *)self) + 0x38) + 1.0;
  }
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  local_78 = (StInfoSSAE *)0x0;
  uStack_70 = 0xffffffff;
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_02 == (CSSBPManager *)0x0) {
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c5c28 to 004c5c2b has its CatchHandler @ 004c5e30 */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar3 = this_02;
  }
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(this_02,5);
  this_01 = (StInfoSSAE *)
            CSprSSBP_CreateSSAE(this_00,"dlg_equ",*(int *)(((unsigned char *)self) + 0x2e4) + 10,
                       *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
  local_78 = (StInfoSSAE *)(this_01);
  if (this_01 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_AddAnime(this_01,"02_dec",0);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xbf8),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xc48),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xc98),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xce8),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xd38),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xd88),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xdd8),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xe28),1);
    FLabel_addPosition(*(FLabel **)(((unsigned char *)this_01) + 0xe28),8.0,-2.0);
    iVar4 = (long)(uintptr_t)this_01;
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0xa,param_1);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0xb,param_2);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0xc,param_3);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0xd,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0xe,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0xf,param_4);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x10,param_5);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x11,param_6);
    CSprSSBP_StInfoSSAE_SetPos(this_01,640.0,360.0);
    puVar5 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x2c0));
    if (puVar5 == *(undefined8 **)(((unsigned char *)self) + 0x2c8)) {
      lift_vector_push_back<CommonDialog_ADD_SSAE_DATA>((void
                  *)(((unsigned char *)self) + 0x2b8),(CommonDialog_ADD_SSAE_DATA *)&local_78);
    }
    else {
      puVar5[1] = (undefined8)(CONCAT44(uStack_6c,uStack_70));
      *puVar5 = (undefined8)(local_78);
      *(undefined8 **)(((unsigned char *)self) + 0x2c0) = puVar5 + 2;
    }
    CommonDialog_addCustomCnaselButton(self,param_7,1041.0,195.0);
    *(int *)(((unsigned char *)self) + 0x254) = param_7;
    CommonDialog_addAtrIcon(self,param_8,593.0,446.0);
  }
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_createEquDecExLine3(0x3c5b60UL, (void *)static_cast<void (*)(CommonDialog *, char *, char *, char *, char *, char *, char *, int, int)>(&CommonDialog_createEquDecExLine3));
