#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// resetMatrixStack @ 0x83d5d4

/* thunk_0x83d5d4() */

void thunk_0x83d5d4(void)

{
  lift_icall((void *)&PTR_initMatrixStack_00bb7a48);
  return;
}


static lift_fn_register lift_reg_thunk_0x83d5d4(0x73d5d4UL, (void *)static_cast<void (*)()>(&thunk_0x83d5d4));
