#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getPosition @ 0x7ff234

/* cocos2d_Node_getPosition() const */

Node * __thiscall cocos2d_Node_getPosition(Node *self)

{
  return (Node *)(((unsigned char *)self) + 0x38);
}


static lift_fn_register lift_reg_cocos2d_Node_getPosition(0x6ff234UL, (void *)static_cast<Node * (*)(Node *)>(&cocos2d_Node_getPosition));
