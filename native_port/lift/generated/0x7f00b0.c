#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getLineWidth @ 0x7f00b0

/* cocos2d_DrawNode_getLineWidth() */

float __thiscall cocos2d_DrawNode_getLineWidth(DrawNode *self)

{
  return (float)*(int *)(((unsigned char *)self) + 0x424);
}


static lift_fn_register lift_reg_cocos2d_DrawNode_getLineWidth(0x6f00b0UL, (void *)static_cast<float (*)(DrawNode *)>(&cocos2d_DrawNode_getLineWidth));
