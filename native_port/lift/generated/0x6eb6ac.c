#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// newInit @ 0x6eb6ac

/* Title_CValkyrieTitleApp_newInit() */

extern "C" void Title_CValkyrieTitleApp_newInit(void)

{
  long lVar1;
  undefined *puVar2;
  undefined *puVar3;
  CCommonMemory *self;
  long lVar4;
  Title *this_00;
  undefined8 local_30;
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  self = (CCommonMemory *)(*(CCommonMemory **)lift_load(&PTR_pCM_00bc1c60, 0, 8));
  *(undefined8 *)lift_load(&PTR_pMessageHead_00bc1518, 0, 8) = 0;
  lVar4 = (decltype(lVar4))CCommonMemory_comMemData(self);
  puVar2 = (decltype(puVar2))lift_load(&PTR_DiscNoMaster_00bc4518, 0, 8);
  *(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) = lVar4;
  *puVar2 = 1;
  *(undefined1 *)(lVar4 + 0x122d) = 1;
  puVar3 = (decltype(puVar3))lift_load(&PTR_g_screen_width_00bc5220, 0, 8);
  puVar2 = (decltype(puVar2))lift_load(&PTR_AllFlag1_00bc2158, 0, 8);
  *(undefined2 *)(lVar4 + 0x5c4) = 0;
  *(undefined4 *)puVar2 = 0;
  *(undefined4 *)puVar3 = 0x18a;
  local_30 = (decltype(local_30))lift_load(&DAT_00a1ab78, 0, 8);
  *(undefined4 *)lift_load(&PTR_g_screen_height_00bc2198, 0, 8) = 0xe0;
  this_00 = (Title *)XpPs1VRam_clearImage((PS1_RECT *)&local_30,'\0','\0','\0');
  Title_TitleDataLoad(this_00);
  CCD_OpenReadMalloc((void **)lift_load(&PTR_pNewTitle_00bc2da0, 0, 8),0x1322);
  LiteDraw_reset((LiteDraw *)lift_load(&PTR_g_liteDrawFade_00bc0548, 0, 8));
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_Title_CValkyrieTitleApp_newInit(0x5eb6acUL, (void *)static_cast<void (*)()>(&Title_CValkyrieTitleApp_newInit));
