#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initMatrixStack @ 0x3c8370

void __thiscall thunk_0x3c8370(Director *self)

{
  lift_icall((void *)&PTR_initMatrixStack_00bb7a48, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c8370(0x2c8370UL, (void *)static_cast<void (*)(Director *)>(&thunk_0x3c8370));
