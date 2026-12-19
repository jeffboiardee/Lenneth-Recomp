#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isIgnoreAnchorPointForPosition @ 0x7ff4f0

/* cocos2d_Node_isIgnoreAnchorPointForPosition() const */

unsigned long __thiscall cocos2d_Node_isIgnoreAnchorPointForPosition(Node *self)

{
  return ((unsigned char *)self)[0x1e2];
}


static lift_fn_register lift_reg_cocos2d_Node_isIgnoreAnchorPointForPosition(0x6ff4f0UL, (void *)static_cast<unsigned long (*)(Node *)>(&cocos2d_Node_isIgnoreAnchorPointForPosition));
