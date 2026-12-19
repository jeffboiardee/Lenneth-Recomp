#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~Node @ 0x7fe774

/* cocos2d_Node_dtor() */

void __thiscall cocos2d_Node_dtor(Node *self)

{
  ~Node(self);
  lift_delete(self);
  return;
}

static lift_fn_register lift_reg_cocos2d_Node_dtor_6fe774(0x6fe774UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_dtor));
