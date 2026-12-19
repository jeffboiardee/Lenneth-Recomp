#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~GLProgramStateCache @ 0x3ccf50

void __thiscall thunk_0x3ccf50(GLProgramStateCache *self)

{
  lift_icall((void *)&PTR__GLProgramStateCache_00bba038, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ccf50(0x2ccf50UL, (void *)static_cast<void (*)(GLProgramStateCache *)>(&thunk_0x3ccf50));
