#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getComponent @ 0x8029c0

/* cocos2d_Node_getComponent(lift_string const&) */

void __thiscall cocos2d_Node_getComponent(Node *self,void *param_1)

{
  if (*(ComponentContainer **)(((unsigned char *)self) + 0x1e8) == (ComponentContainer *)0x0) {
    return;
  }
  cocos2d_ComponentContainer_get(*(ComponentContainer **)(((unsigned char *)self) + 0x1e8),param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_getComponent(0x7029c0UL, (void *)static_cast<void (*)(Node *, void *)>(&cocos2d_Node_getComponent));
