#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// batchDraw @ 0x3c8670

void __thiscall thunk_0x3c8670(MeshCommand *self)

{
  lift_icall((void *)&PTR_batchDraw_00bb7bc8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c8670(0x2c8670UL, (void *)static_cast<void (*)(MeshCommand *)>(&thunk_0x3c8670));
