#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Size @ 0x3b9770

void __thiscall thunk_0x3b9770(Size *self)

{
  lift_icall((void *)&PTR_Size_00bb0448, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b9770(0x2b9770UL, (void *)static_cast<void (*)(Size *)>(&thunk_0x3b9770));
