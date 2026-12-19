#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// destroyInstance @ 0x82539c

/* cocos2d_FileUtils_destroyInstance() */

void cocos2d_FileUtils_destroyInstance(void)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_sharedFileUtils_00bc38f8, 0, 8);
  if (*(long **)lift_load(&PTR_s_sharedFileUtils_00bc38f8, 0, 8) != (long *)0x0) {
    lift_icall((void *)(**(long **)(*(unsigned char **)&PTR_s_sharedFileUtils_00bc38f8) + 8), *(long **)(*(unsigned char **)&PTR_s_sharedFileUtils_00bc38f8));
  }
  *(undefined8 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_FileUtils_destroyInstance(0x72539cUL, (void *)static_cast<void (*)()>(&cocos2d_FileUtils_destroyInstance));
