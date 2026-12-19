#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setLineWidth @ 0x7f00a8

/* cocos2d_DrawNode_setLineWidth(int) */

void __thiscall cocos2d_DrawNode_setLineWidth(DrawNode *self,int param_1)

{
  *(int *)(((unsigned char *)self) + 0x424) = param_1;
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_setLineWidth(0x6f00a8UL, (void *)static_cast<void (*)(DrawNode *, int)>(&cocos2d_DrawNode_setLineWidth));
