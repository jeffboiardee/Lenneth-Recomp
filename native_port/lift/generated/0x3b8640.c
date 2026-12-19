#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// reloadAllTextures @ 0x3b8640

void lift_c_cocos2d_VolatileTextureMgr_reloadAllTextures__0x3b8640(void);
void lift_c_cocos2d_VolatileTextureMgr_reloadAllTextures__0x3b8640(void)

{
  lift_icall((void *)&PTR_reloadAllTextures_00bafbb0);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_VolatileTextureMgr_reloadAllTextures__0x3b8640(0x2b8640UL, reinterpret_cast<void *>(&lift_c_cocos2d_VolatileTextureMgr_reloadAllTextures__0x3b8640));
