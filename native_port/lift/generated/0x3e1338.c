#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getUserObject @ 0x3e1338

/* cocos2d_Node_getUserObject() */

undefined8 __thiscall cocos2d_Node_getUserObject(Node *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 0x1b8);
}


static lift_fn_register lift_reg_cocos2d_Node_getUserObject(0x2e1338UL, (void *)static_cast<undefined8 (*)(Node *)>(&cocos2d_Node_getUserObject));
