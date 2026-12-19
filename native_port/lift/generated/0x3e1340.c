#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getUserObject @ 0x3e1340

/* cocos2d_Node_getUserObject() const */

undefined8 __thiscall cocos2d_Node_getUserObject__0x3e1340(Node *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 0x1b8);
}


static lift_fn_register lift_reg_cocos2d_Node_getUserObject(0x2e1340UL, (void *)static_cast<undefined8 (*)(Node *)>(&cocos2d_Node_getUserObject__0x3e1340));
