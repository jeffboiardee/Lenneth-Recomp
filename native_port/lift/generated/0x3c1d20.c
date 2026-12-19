#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// preBatchDraw @ 0x3c1d20

void __thiscall thunk_0x3c1d20(MeshCommand *self)

{
  lift_icall((void *)&PTR_preBatchDraw_00bb4720, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c1d20(0x2c1d20UL, (void *)static_cast<void (*)(MeshCommand *)>(&thunk_0x3c1d20));
