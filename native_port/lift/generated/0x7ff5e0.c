#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUserObject @ 0x7ff5e0

/* cocos2d_Node_setUserObject(cocos2d::Ref*) */

void __thiscall cocos2d_Node_setUserObject(Node *self,Ref *param_1)

{
  if (param_1 != (Ref *)0x0) {
    cocos2d_Ref_retain(param_1);
  }
  if (*(Ref **)(((unsigned char *)self) + 0x1b8) != (Ref *)0x0) {
    cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x1b8));
  }
  *(Ref **)(((unsigned char *)self) + 0x1b8) = param_1;
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setUserObject(0x6ff5e0UL, (void *)static_cast<void (*)(Node *, Ref *)>(&cocos2d_Node_setUserObject));
