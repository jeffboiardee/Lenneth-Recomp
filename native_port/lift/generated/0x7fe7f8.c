#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getDescription @ 0x7fe7f8

/* cocos2d_Node_getDescription() const */

void __thiscall cocos2d_Node_getDescription(Node *self)

{
  cocos2d_StringUtils_format("<Node | Tag = %d",(ulong)*(uint *)(((unsigned char *)self) + 0x188));
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_getDescription(0x6fe7f8UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_getDescription));
