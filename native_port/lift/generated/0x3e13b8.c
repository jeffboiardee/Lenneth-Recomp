#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateColor @ 0x3e13b8

/* cocos2d_Node_updateColor() */

void cocos2d_Node_updateColor(void)

{
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_updateColor(0x2e13b8UL, (void *)static_cast<void (*)()>(&cocos2d_Node_updateColor));
