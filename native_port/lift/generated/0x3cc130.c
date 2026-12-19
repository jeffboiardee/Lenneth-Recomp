#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// applyFBO @ 0x3cc130

void __thiscall thunk_0x3cc130(FrameBuffer *self)

{
  lift_icall((void *)&PTR_applyFBO_00bb9928, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cc130(0x2cc130UL, (void *)static_cast<void (*)(FrameBuffer *)>(&thunk_0x3cc130));
