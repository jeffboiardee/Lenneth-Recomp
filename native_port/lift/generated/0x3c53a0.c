#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// resetMatrixStack @ 0x3c53a0

void thunk_0x3c53a0(void)

{
  lift_icall((void *)&PTR_resetMatrixStack_00bb6260);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c53a0(0x2c53a0UL, (void *)static_cast<void (*)()>(&thunk_0x3c53a0));
