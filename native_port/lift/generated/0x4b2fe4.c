#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addCharVpProg @ 0x4b2fe4

/* GFontManager_addCharVpProg(float, float, float, int, unsigned int) */

void GFontManager_addCharVpProg(float param_1,float param_2,float param_3,int param_4,uint param_5)

{
  char *pcVar1;
  
  pcVar1 = (char *)MessageAccess_toUtf8Str(param_5,(char *)0x0);
  GFontManager_addStringVpProgFunc(param_1,param_2,param_3,param_4,pcVar1);
  return;
}


static lift_fn_register lift_reg_GFontManager_addCharVpProg(0x3b2fe4UL, (void *)static_cast<void (*)(float, float, float, int, uint)>(&GFontManager_addCharVpProg));
