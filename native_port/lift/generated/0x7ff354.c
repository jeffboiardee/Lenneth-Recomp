#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getNormalizedPosition @ 0x7ff354

/* cocos2d_Node_getNormalizedPosition() const */

Node * __thiscall cocos2d_Node_getNormalizedPosition(Node *self)

{
  return (Node *)(((unsigned char *)self) + 0x44);
}


static lift_fn_register lift_reg_cocos2d_Node_getNormalizedPosition(0x6ff354UL, (void *)static_cast<Node * (*)(Node *)>(&cocos2d_Node_getNormalizedPosition));
