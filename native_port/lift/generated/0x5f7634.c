#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~GameOverPicture @ 0x5f7634

/* Battle_GameOverPicture_dtor() */

void __thiscall Battle_GameOverPicture_dtor(GameOverPicture *self)

{
  long lVar1;
  XpPicture *this_00;
  undefined8 local_40;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
                    /* try { // try from 005f7670 to 005f7697 has its CatchHandler @ 005f76e4 */
  xpLibgpu_PutDispDrawEnv((VPSP_DISP_DRAW_ENV *)((*(unsigned char **)&PTR_FldDB_00bc4348) + (long)*(int *)lift_load(&PTR_obi_00bc06b8, 0, 8) * 0x80));
  this_00 = (XpPicture *)(*(XpPicture **)self);
  if (this_00 != (XpPicture *)0x0) {
    XpPicture_dtor(this_00);
    lift_delete(this_00);
  }
  *(undefined8 *)self = 0;
  xpLibgpu_SetDispMask(0);
  local_40 = (decltype(local_40))lift_load(&DAT_00a12600, 0, 8);
                    /* try { // try from 005f76a4 to 005f76b7 has its CatchHandler @ 005f76e0 */
  XpPs1VRam_clearImage((PS1_RECT *)&local_40,'\0','\0','\0');
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_Battle_GameOverPicture_dtor(0x4f7634UL, (void *)static_cast<void (*)(GameOverPicture *)>(&Battle_GameOverPicture_dtor));
