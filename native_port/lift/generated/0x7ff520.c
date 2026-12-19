#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getTag @ 0x7ff520

/* cocos2d_Node_getTag() const */

undefined4 __thiscall cocos2d_Node_getTag(Node *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x188);
}


static lift_fn_register lift_reg_cocos2d_Node_getTag(0x6ff520UL, (void *)static_cast<undefined4 (*)(Node *)>(&cocos2d_Node_getTag));
