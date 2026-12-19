#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createLoadLogo @ 0x422974

/* CVPDataBase_createLoadLogo() */

void CVPDataBase_createLoadLogo(void)

{
  undefined *puVar1;
  CSprSSBP *self;
  CSSBPManager *this_00;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_00 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_00 == (CSSBPManager *)0x0) {
    this_00 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0042299c to 0042299f has its CatchHandler @ 00422a68 */
    CSSBPManager_CSSBPManager(this_00);
    *(CSSBPManager **)puVar1 = this_00;
  }
  self = (CSprSSBP *)CSSBPManager_GetSSBP((long)(uintptr_t)this_00, 7);
  *(uint64_t *)&DAT_00c23d60 = (uint64_t)((StInfoSSAE *)
                 CSprSSBP_CreateSSAE(self,"load_img",0x30000000,*(Node **)((*(unsigned char **)&PTR_s_game_layer_00bc4868) + 0x10))
  );
  CSprSSBP_StInfoSSAE_AddAnime(lift_load_arg(&DAT_00c23d60),"01_loading",0);
  CSprSSBP_StInfoSSAE_AddAnime(lift_load_arg(&DAT_00c23d60),"02_end",0);
  CSprSSBP_StInfoSSAE_AddAnime(lift_load_arg(&DAT_00c23d60),"03",0);
  CSprSSBP_StInfoSSAE_SetPos(lift_load_arg(&DAT_00c23d60),640.0,360.0);
  CSprSSBP_StInfoSSAE_ChangeAnime(lift_load_arg(&DAT_00c23d60),2,false);
  CSprSSBP_StInfoSSAE_Play(lift_load_arg(&DAT_00c23d60),false);
  FLabel_setDrawType(*(FLabel **)(lift_load(&DAT_00c23d60, 0, 8) + 0x9c8),1);
  FLabel_setDrawType(*(FLabel **)(lift_load(&DAT_00c23d60, 0, 8) + 0xa18),1);
  return;
}


static lift_fn_register lift_reg_CVPDataBase_createLoadLogo(0x322974UL, (void *)static_cast<void (*)()>(&CVPDataBase_createLoadLogo));
