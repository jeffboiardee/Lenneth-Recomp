#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addCharVpProg @ 0x4b2f9c

/* GFontManager_addCharVpProg(float, float, float, unsigned int) */

void GFontManager_addCharVpProg(float param_1,float param_2,float param_3,uint param_4)

{
  char *pcVar1;
  
  pcVar1 = (char *)MessageAccess_toUtf8Str(param_4,(char *)0x0);
  GFontManager_addStringVpProgFunc(param_1,param_2,param_3,0xfffff,pcVar1);
  return;
}


static lift_fn_register lift_reg_GFontManager_addCharVpProg(0x3b2f9cUL, (void *)static_cast<void (*)(float, float, float, uint)>(&GFontManager_addCharVpProg));
