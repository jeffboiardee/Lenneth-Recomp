#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createEquWepExLine3 @ 0x4c4c58

/* CommonDialog_createEquWepExLine3(char const*, char const*, char const*, char const*, char
   const*, char const*, char const*, char const*, char const*, char const*, char const*, char
   const*, int, int) */

void __thiscall
CommonDialog_createEquWepExLine3(CommonDialog *self,char *param_1,char *param_2,char *param_3,char *param_4,char *param_5,
          char *param_6,char *param_7,char *param_8,char *param_9,char *param_10,char *param_11,
          char *param_12,int param_13,int param_14)

{
  long lVar1;
  undefined8 uVar2;
  undefined *puVar3;
  long iVar4;
  CSprSSBP *this_00;
  StInfoSSAE *this_01;
  undefined8 *puVar5;
  CSSBPManager *this_02;
  StInfoSSAE *local_88;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  long local_78;
  
  lVar1 = tpidr_el0;
  local_78 = *(long *)(lVar1 + 0x28);
  CommonDialog_createBackGround(self);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x48), *(long **)(((unsigned char *)self) + 0x260),1);
  uVar2 = (decltype(uVar2))lift_load(&DAT_009e86c0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = lift_load(&DAT_009e8668, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar2;
  if (489.0 < *(float *)(((unsigned char *)self) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x34) = *(float *)(((unsigned char *)self) + 0x38) + 1.0;
  }
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  local_88 = (StInfoSSAE *)0x0;
  uStack_80 = 0xffffffff;
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_02 == (CSSBPManager *)0x0) {
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c4d24 to 004c4d27 has its CatchHandler @ 004c5078 */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar3 = this_02;
  }
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(this_02,5);
  this_01 = (StInfoSSAE *)
            CSprSSBP_CreateSSAE(this_00,"dlg_l_04_equ",*(int *)(((unsigned char *)self) + 0x2e4) + 10,
                       *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
  local_88 = (StInfoSSAE *)(this_01);
  if (this_01 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_AddAnime(this_01,"04_equ",0);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0x8d8),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0x928),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0x978),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0x9c8),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xa18),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xa68),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xab8),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xb08),1);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xb58),1);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xba8),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xbf8),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xc48),7);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xc98),1);
    FLabel_setDrawType(*(FLabel **)(((unsigned char *)this_01) + 0xce8),1);
    FLabel_addPositionX(*(FLabel **)(((unsigned char *)this_01) + 0xb08),14.0);
    FLabel_addPositionX(*(FLabel **)(((unsigned char *)this_01) + 0xb58),14.0);
    FLabel_addPosition(*(FLabel **)(((unsigned char *)this_01) + 0xc98),14.0,-2.0);
    FLabel_addPosition(*(FLabel **)(((unsigned char *)this_01) + 0xce8),8.0,-2.0);
    FLabel_addPosition(*(FLabel **)(((unsigned char *)this_01) + 0xba8),4.0,4.0);
    FLabel_addPosition(*(FLabel **)(((unsigned char *)this_01) + 0xbf8),4.0,4.0);
    FLabel_addPosition(*(FLabel **)(((unsigned char *)this_01) + 0xc48),4.0,4.0);
    iVar4 = (long)(uintptr_t)this_01;
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x0,param_1);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x1,param_2);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x2,param_3);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x3,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x4,&DAT_00a3a3e5);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x5,param_4);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x6,param_5);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x7,param_6);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x8,param_7);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0x9,param_8);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0xa,param_9);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0xb,param_10);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0xc,param_11);
    CSprSSBP_StInfoSSAE_SetString(iVar4,(char *)0xd,param_12);
    CSprSSBP_StInfoSSAE_SetPos(this_01,640.0,360.0);
    puVar5 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x2c0));
    if (puVar5 == *(undefined8 **)(((unsigned char *)self) + 0x2c8)) {
      lift_vector_push_back<CommonDialog_ADD_SSAE_DATA>((void
                  *)(((unsigned char *)self) + 0x2b8),(CommonDialog_ADD_SSAE_DATA *)&local_88);
    }
    else {
      puVar5[1] = (undefined8)(CONCAT44(uStack_7c,uStack_80));
      *puVar5 = (undefined8)(local_88);
      *(undefined8 **)(((unsigned char *)self) + 0x2c0) = puVar5 + 2;
    }
    CommonDialog_addCustomCnaselButton(self,param_13,1041.0,150.0);
    *(int *)(((unsigned char *)self) + 0x254) = param_13;
    CommonDialog_addAtrIcon(self,param_14,593.0,542.0);
  }
  if (*(long *)(lVar1 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_createEquWepExLine3(0x3c4c58UL, (void *)static_cast<void (*)(CommonDialog *, char *, char *, char *, char *, char *, char *, char *, char *, char *, char *, char *, char *, int, int)>(&CommonDialog_createEquWepExLine3));
