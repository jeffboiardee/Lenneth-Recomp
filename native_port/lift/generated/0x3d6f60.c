#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getMaterialID @ 0x3d6f60

void __thiscall thunk_0x3d6f60(MeshCommand *self)

{
  lift_icall((void *)&PTR_getMaterialID_00bbf040, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d6f60(0x2d6f60UL, (void *)static_cast<void (*)(MeshCommand *)>(&thunk_0x3d6f60));
