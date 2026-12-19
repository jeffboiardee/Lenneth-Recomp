#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FrameWallNode @ 0x4cabf8

/* thunk_0x4cabf8() */

void __thiscall thunk_0x4cabf8(FrameWallNode *self)

{
  lift_icall((void *)&PTR__Node_00bb47f0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x4cabf8(0x3cabf8UL, (void *)static_cast<void (*)(FrameWallNode *)>(&thunk_0x4cabf8));
