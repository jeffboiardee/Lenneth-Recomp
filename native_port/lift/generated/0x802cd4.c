#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getColor @ 0x802cd4

/* cocos2d_Node_getColor() const */

Node * __thiscall cocos2d_Node_getColor(Node *self)

{
  return (Node *)(((unsigned char *)self) + 0x1f5);
}


static lift_fn_register lift_reg_cocos2d_Node_getColor(0x702cd4UL, (void *)static_cast<Node * (*)(Node *)>(&cocos2d_Node_getColor));
