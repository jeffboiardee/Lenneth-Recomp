#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addAtrIcon @ 0x4bd5a0

/* CommonDialog_addAtrIcon(int, float, float) */

void __thiscall CommonDialog_addAtrIcon(CommonDialog *self,int param_1,float param_2,float param_3)

{
  undefined8 *puVar1;
  long lVar2;
  undefined *puVar3;
  CSprSSBP *this_00;
  StInfoSSAE *this_01;
  undefined8 *puVar4;
  CSSBPManager *this_02;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  long local_58;
  
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  if (param_1 != -1) {
    this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
    if (this_02 == (CSSBPManager *)0x0) {
      this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004bd5fc to 004bd5ff has its CatchHandler @ 004bd708 */
      CSSBPManager_CSSBPManager(this_02);
      *(CSSBPManager **)puVar3 = this_02;
    }
    this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(this_02,5);
    this_01 = (StInfoSSAE *)
              CSprSSBP_CreateSSAE(this_00,"dlg_icon_atr",*(int *)(((unsigned char *)self) + 0x2e4) + 0xb,
                         *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
    if (this_01 != (StInfoSSAE *)0x0) {
      if (param_1 - 1U < 6) {
        CSprSSBP_StInfoSSAE_AddAnime(this_01,((char **)&PTR_s_01_flame_00b88940)[(int)(param_1 - 1U)],0);
      }
      CSprSSBP_StInfoSSAE_ChangeAnime(this_01,0,false);
      CSprSSBP_StInfoSSAE_Play(this_01,true);
      ((unsigned char *)this_01)[5] = (unsigned char)0x0;
      CSprSSBP_StInfoSSAE_SetPos(this_01,param_2,param_3);
      uStack_78 = 0;
      local_80 = 0;
      uStack_68 = 0;
      uStack_70 = 0;
      puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
      if ((void *)puVar1 < *(undefined8 **)(((unsigned char *)self) + 0x1c0)) {
        puVar4 = (undefined8 *)(puVar1 + 4);
        puVar1[1] = (undefined8)(0);
        *puVar1 = (undefined8)(0);
        puVar1[3] = (undefined8)(0);
        puVar1[2] = (undefined8)(0);
        *(undefined8 **)(((unsigned char *)self) + 0x1b8) = puVar4;
      }
      else {
        lift_vector_push_back<CommonDialogButtons::BUTTON_INFO>((void
                    *)(((unsigned char *)self) + 0x1b0),(BUTTON_INFO *)&local_80);
        puVar4 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x1b8));
      }
      puVar4[-4] = (undefined8)(this_01);
      *(undefined4 *)(puVar4 + -2) = 0;
      *(undefined2 *)((long)puVar4 + -0xc) = 0x101;
      puVar4[-3] = (undefined8)(0xffffffff);
    }
  }
  if (*(long *)(lVar2 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_addAtrIcon(0x3bd5a0UL, (void *)static_cast<void (*)(CommonDialog *, int, float, float)>(&CommonDialog_addAtrIcon));
