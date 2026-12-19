#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setTag @ 0x7ff528

/* cocos2d_Node_setTag(int) */

void __thiscall cocos2d_Node_setTag(Node *self,int param_1)

{
  *(int *)(((unsigned char *)self) + 0x188) = param_1;
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setTag(0x6ff528UL, (void *)static_cast<void (*)(Node *, int)>(&cocos2d_Node_setTag));
