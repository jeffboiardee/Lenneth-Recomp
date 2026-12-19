#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUserData @ 0x7ff5d8

/* cocos2d_Node_setUserData(void*) */

void __thiscall cocos2d_Node_setUserData(Node *self,void *param_1)

{
  *(void **)(((unsigned char *)self) + 0x1b0) = param_1;
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setUserData(0x6ff5d8UL, (void *)static_cast<void (*)(Node *, void *)>(&cocos2d_Node_setUserData));
