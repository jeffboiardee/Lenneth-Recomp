#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getBlendFunc @ 0x7f0094

/* cocos2d_DrawNode_getBlendFunc() const */

DrawNode * __thiscall cocos2d_DrawNode_getBlendFunc(DrawNode *self)

{
  return (DrawNode *)(((unsigned char *)self) + 800);
}


static lift_fn_register lift_reg_cocos2d_DrawNode_getBlendFunc(0x6f0094UL, (void *)static_cast<DrawNode * (*)(DrawNode *)>(&cocos2d_DrawNode_getBlendFunc));
