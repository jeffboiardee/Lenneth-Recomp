#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// LogoMainInit @ 0x6ea270

/* Title_LogoMainInit() */

bool Title_LogoMainInit(void)

{
  bool bVar1;
  undefined8 *puVar2;
  
  bVar1 = *(char *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x5c6) != '\t';
  if (bVar1) {
    Title_LogoInit();
    Camp_FadeInit(0,0x3c);
    puVar2 = (undefined8 *)Title_GetActionBuffer();
    *puVar2 = (undefined8)(lift_load(&PTR_LogoEnix_00bc39e0, 0, 8));
    puVar2 = (undefined8 *)Title_GetActionBuffer();
    *puVar2 = (undefined8)(lift_load(&PTR_CheckFirstCard_00bc1118, 0, 8));
    puVar2 = (undefined8 *)Title_GetActionBuffer();
    *puVar2 = (undefined8)(lift_load(&PTR_CheckAnalogLed_00bc1cd0, 0, 8));
    xpLibgpu_SetDispMask(1);
  }
  return bVar1;
}


static lift_fn_register lift_reg_Title_LogoMainInit(0x5ea270UL, (void *)static_cast<bool (*)()>(&Title_LogoMainInit));
