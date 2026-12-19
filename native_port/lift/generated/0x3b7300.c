#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawBatchedTriangles @ 0x3b7300

void __thiscall thunk_0x3b7300(Renderer *self)

{
  lift_icall((void *)&PTR_drawBatchedTriangles_00baf210, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b7300(0x2b7300UL, (void *)static_cast<void (*)(Renderer *)>(&thunk_0x3b7300));
