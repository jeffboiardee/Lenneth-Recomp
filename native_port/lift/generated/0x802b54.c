#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getDisplayedOpacity @ 0x802b54

/* cocos2d_Node_getDisplayedOpacity() const */

unsigned long __thiscall cocos2d_Node_getDisplayedOpacity(Node *self)

{
  return ((unsigned char *)self)[0x1f0];
}


static lift_fn_register lift_reg_cocos2d_Node_getDisplayedOpacity(0x702b54UL, (void *)static_cast<unsigned long (*)(Node *)>(&cocos2d_Node_getDisplayedOpacity));
