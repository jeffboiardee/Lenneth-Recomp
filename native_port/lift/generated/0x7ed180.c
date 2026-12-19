#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~DrawNode @ 0x7ed180

/* cocos2d_DrawNode_dtor() */

void __thiscall cocos2d_DrawNode_dtor__0x7ed180(DrawNode *self)

{
  ~DrawNode(self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_dtor__0x7ed180(0x6ed180UL, reinterpret_cast<void *>(&cocos2d_DrawNode_dtor__0x7ed180));
