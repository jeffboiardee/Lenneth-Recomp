#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getChildren @ 0x3e1310

/* cocos2d_Node_getChildren() const */

Node * __thiscall cocos2d_Node_getChildren__0x3e1310(Node *self)

{
  return (Node *)(((unsigned char *)self) + 0x160);
}


static lift_fn_register lift_reg_cocos2d_Node_getChildren(0x2e1310UL, (void *)static_cast<Node * (*)(Node *)>(&cocos2d_Node_getChildren__0x3e1310));
