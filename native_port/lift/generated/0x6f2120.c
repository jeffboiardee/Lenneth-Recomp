#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getInstance @ 0x6f2120

/* cocos2d_Application_getInstance() */

undefined8 cocos2d_Application_getInstance(void)

{
  return *(undefined8 *)lift_load(&PTR_sm_pSharedApplication_00bc19a0, 0, 8);
}


static lift_fn_register lift_reg_cocos2d_Application_getInstance(0x5f2120UL, (void *)static_cast<undefined8 (*)()>(&cocos2d_Application_getInstance));
