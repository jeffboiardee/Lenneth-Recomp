#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getScale @ 0x7ff124

/* cocos2d_Node_getScale() const */

undefined4 __thiscall cocos2d_Node_getScale(Node *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x2c);
}


static lift_fn_register lift_reg_cocos2d_Node_getScale(0x6ff124UL, (void *)static_cast<undefined4 (*)(Node *)>(&cocos2d_Node_getScale));
