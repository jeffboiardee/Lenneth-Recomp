#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getOrCreateDefaultFBO @ 0x3c7430

void thunk_0x3c7430(GLView *param_1)

{
  lift_icall((void *)&PTR_getOrCreateDefaultFBO_00bb72a8, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c7430(0x2c7430UL, (void *)static_cast<void (*)(GLView *)>(&thunk_0x3c7430));
