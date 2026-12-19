#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FrameWallNode @ 0x4cabfc

/* FrameWallNode_dtor() */

void __thiscall FrameWallNode_dtor(FrameWallNode *self)

{
  cocos2d_Node_dtor((Node *)self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_FrameWallNode_dtor(0x3cabfcUL, (void *)static_cast<void (*)(FrameWallNode *)>(&FrameWallNode_dtor));
