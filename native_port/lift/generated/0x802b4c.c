#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getOpacity @ 0x802b4c

/* cocos2d_Node_getOpacity() const */

unsigned long __thiscall cocos2d_Node_getOpacity(Node *self)

{
  return ((unsigned char *)self)[0x1f1];
}


static lift_fn_register lift_reg_cocos2d_Node_getOpacity(0x702b4cUL, (void *)static_cast<unsigned long (*)(Node *)>(&cocos2d_Node_getOpacity));
