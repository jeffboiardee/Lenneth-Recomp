#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeComponent @ 0x802b1c

/* cocos2d_Node_removeComponent(lift_string const&) */

void __thiscall cocos2d_Node_removeComponent(Node *self,void *param_1)

{
  if (*(ComponentContainer **)(((unsigned char *)self) + 0x1e8) == (ComponentContainer *)0x0) {
    return;
  }
  cocos2d_ComponentContainer_remove(*(ComponentContainer **)(((unsigned char *)self) + 0x1e8),param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_removeComponent(0x702b1cUL, (void *)static_cast<void (*)(Node *, void *)>(&cocos2d_Node_removeComponent));
