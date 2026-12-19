#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// useMaterial @ 0x3c7f70

void __thiscall thunk_0x3c7f70(TrianglesCommand *self)

{
  lift_icall((void *)&PTR_useMaterial_00bb7848, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c7f70(0x2c7f70UL, (void *)static_cast<void (*)(TrianglesCommand *)>(&thunk_0x3c7f70));
