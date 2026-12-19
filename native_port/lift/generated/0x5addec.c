#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5addec

/* GodCamp_GCBack_initvars_init() */

extern "C" void GodCamp_GCBack_initvars_init(void)

{
  undefined *puVar1;
  undefined *puVar2;
  XpPicture *pXVar3;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_g_pic_gcmap_00bc5b00, 0, 8);
  pXVar3 = (XpPicture *)(*(XpPicture **)lift_load(&PTR_g_pic_gcmap_00bc5b00, 0, 8));
  if (pXVar3 != (XpPicture *)0x0) {
    XpPicture_dtor(pXVar3);
    lift_delete(pXVar3);
  }
  puVar1 = (decltype(puVar1))lift_load(&PTR_g_pic_gcback_00bc3f50, 0, 8);
  *(undefined8 *)puVar2 = 0;
  pXVar3 = (XpPicture *)(*(XpPicture **)puVar1);
  if (pXVar3 != (XpPicture *)0x0) {
    XpPicture_dtor(pXVar3);
    lift_delete(pXVar3);
  }
  *(undefined8 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_GodCamp_GCBack_initvars_init(0x4addecUL, (void *)static_cast<void (*)()>(&GodCamp_GCBack_initvars_init));
