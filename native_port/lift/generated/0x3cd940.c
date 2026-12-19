#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// TrianglesCommand @ 0x3cd940

void __thiscall thunk_0x3cd940(TrianglesCommand *self)

{
  lift_icall((void *)&PTR_TrianglesCommand_00bba530, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cd940(0x2cd940UL, (void *)static_cast<void (*)(TrianglesCommand *)>(&thunk_0x3cd940));
