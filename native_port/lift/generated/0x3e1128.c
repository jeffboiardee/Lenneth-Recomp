#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// BackKeyAnimManager @ 0x3e1128

/* BackKeyAnimManager_BackKeyAnimManager() */

void __thiscall BackKeyAnimManager_BackKeyAnimManager(BackKeyAnimManager *self)

{
  long lVar1;
  undefined *puVar2;
  CSprSSBP *this_00;
  StInfoSSAE *this_01;
  CSSBPManager *this_02;
  float local_4c;
  undefined8 local_48;
  float local_40;
  undefined4 uStack_3c;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  *(undefined8 *)self = 0;
  cocos2d_Size_Size((Size *)&local_40);
  cocos2d_Size_Size((Size *)&local_48);
  local_40 = *(float *)lift_load(&PTR_s_gameViewFullWidth_00bc2b40, 0, 8);
  uStack_3c = *(undefined4 *)lift_load(&PTR_s_gameViewFullHeight_00bc5f48, 0, 8);
  local_48 = (decltype(local_48))lift_load(&DAT_009c71f0, 0, 8);
  cocos2d::Size::operator-((Size *)&local_40,(Size *)&local_48);
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_02 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_02 == (CSSBPManager *)0x0) {
    this_02 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 003e11b4 to 003e11b7 has its CatchHandler @ 003e1270 */
    CSSBPManager_CSSBPManager(this_02);
    *(CSSBPManager **)puVar2 = this_02;
  }
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(this_02,0xb);
  this_01 = (StInfoSSAE *)
            CSprSSBP_CreateSSAE(this_00,"stsbar_info_backkey",0,*(Node **)((*(unsigned char **)&PTR_s_game_layer_00bc4868) + 0x18))
  ;
  *(StInfoSSAE **)self = this_01;
  if (this_01 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_AddAnime(this_01,"info",0);
    CSprSSBP_StInfoSSAE_SetPrio(*(StInfoSSAE **)self,0x2789);
    CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)self,local_40 * 0.5,
               (720.0 - *(float *)lift_load(&PTR_s_gameViewOffsetRatioY_00bc1c70, 0, 8) * local_4c) + -43.0);
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_BackKeyAnimManager_BackKeyAnimManager(0x2e1128UL, (void *)static_cast<void (*)(BackKeyAnimManager *)>(&BackKeyAnimManager_BackKeyAnimManager));
