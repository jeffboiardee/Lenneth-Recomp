#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isRunning @ 0x7ff4d0

/* cocos2d_Node_isRunning() const */

unsigned long __thiscall cocos2d_Node_isRunning(Node *self)

{
  return ((unsigned char *)self)[0x1e0];
}


static lift_fn_register lift_reg_cocos2d_Node_isRunning(0x6ff4d0UL, (void *)static_cast<unsigned long (*)(Node *)>(&cocos2d_Node_isRunning));
