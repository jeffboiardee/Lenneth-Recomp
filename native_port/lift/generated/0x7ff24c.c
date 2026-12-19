#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getPosition @ 0x7ff24c

/* cocos2d_Node_getPosition(float*, float*) const */

void __thiscall cocos2d_Node_getPosition(Node *self,float *param_1,float *param_2)

{
  *param_1 = *(float *)(((unsigned char *)self) + 0x38);
  *param_2 = *(float *)(((unsigned char *)self) + 0x3c);
  return;
}

static lift_fn_register lift_reg_cocos2d_Node_getPosition_6ff24c(0x6ff24cUL, (void *)static_cast<void (*)(Node *, float *, float *)>(&cocos2d_Node_getPosition));
