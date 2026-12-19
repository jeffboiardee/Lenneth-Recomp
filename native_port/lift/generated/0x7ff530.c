#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getName @ 0x7ff530

/* cocos2d_Node_getName() const */

Node * __thiscall cocos2d_Node_getName(Node *self)

{
  return (Node *)(((unsigned char *)self) + 400);
}


static lift_fn_register lift_reg_cocos2d_Node_getName(0x6ff530UL, (void *)static_cast<Node * (*)(Node *)>(&cocos2d_Node_getName));
