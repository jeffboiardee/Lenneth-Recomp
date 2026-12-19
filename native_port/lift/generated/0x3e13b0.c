#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isOpacityModifyRGB @ 0x3e13b0

/* cocos2d_Node_isOpacityModifyRGB() const */

undefined8 cocos2d_Node_isOpacityModifyRGB(void)

{
  return 0;
}


static lift_fn_register lift_reg_cocos2d_Node_isOpacityModifyRGB(0x2e13b0UL, (void *)static_cast<undefined8 (*)()>(&cocos2d_Node_isOpacityModifyRGB));
