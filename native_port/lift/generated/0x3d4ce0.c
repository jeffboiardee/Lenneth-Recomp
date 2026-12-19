#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// postBatchDraw @ 0x3d4ce0

void __thiscall thunk_0x3d4ce0(MeshCommand *self)

{
  lift_icall((void *)&PTR_postBatchDraw_00bbdf00, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d4ce0(0x2d4ce0UL, (void *)static_cast<void (*)(MeshCommand *)>(&thunk_0x3d4ce0));
