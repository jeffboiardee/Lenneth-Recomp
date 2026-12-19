#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setOpacityModifyRGB @ 0x3e13ac

/* cocos2d_Node_setOpacityModifyRGB(bool) */

bool cocos2d_Node_setOpacityModifyRGB(bool param_1)

{
  return param_1;
}


static lift_fn_register lift_reg_cocos2d_Node_setOpacityModifyRGB(0x2e13acUL, (void *)static_cast<bool (*)(bool)>(&cocos2d_Node_setOpacityModifyRGB));
