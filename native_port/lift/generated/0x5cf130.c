#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5cf130

/* WldMap_WMScan_initvars_init() */

extern "C" void WldMap_WMScan_initvars_init(void)

{
  undefined *puVar1;
  undefined *puVar2;
  XpPicture *pXVar3;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_g_pic_scanmap_00bc22d8, 0, 8);
  pXVar3 = (XpPicture *)(*(XpPicture **)lift_load(&PTR_g_pic_scanmap_00bc22d8, 0, 8));
  if (pXVar3 != (XpPicture *)0x0) {
    XpPicture_dtor(pXVar3);
    lift_delete(pXVar3);
  }
  puVar2 = (decltype(puVar2))lift_load(&PTR_g_pic_scan_00bc4418, 0, 8);
  *(undefined8 *)puVar1 = 0;
  pXVar3 = (XpPicture *)(*(XpPicture **)puVar2);
  if (pXVar3 != (XpPicture *)0x0) {
    XpPicture_dtor(pXVar3);
    lift_delete(pXVar3);
  }
  pXVar3 = (XpPicture *)(*(XpPicture **)(puVar2 + 8));
  *(undefined8 *)puVar2 = 0;
  if (pXVar3 != (XpPicture *)0x0) {
    XpPicture_dtor(pXVar3);
    lift_delete(pXVar3);
  }
  *(undefined8 *)(puVar2 + 8) = 0;
  return;
}


static lift_fn_register lift_reg_WldMap_WMScan_initvars_init(0x4cf130UL, (void *)static_cast<void (*)()>(&WldMap_WMScan_initvars_init));
