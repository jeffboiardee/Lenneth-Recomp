#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// QuadCommand @ 0x3c7220

void __thiscall thunk_0x3c7220(QuadCommand *self)

{
  lift_icall((void *)&PTR_QuadCommand_00bb71a0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c7220(0x2c7220UL, (void *)static_cast<void (*)(QuadCommand *)>(&thunk_0x3c7220));
