#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// shutdownFreeType @ 0x3bdab0

void thunk_0x3bdab0(void)

{
  lift_icall((void *)&PTR_shutdownFreeType_00bb25e8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bdab0(0x2bdab0UL, (void *)static_cast<void (*)()>(&thunk_0x3bdab0));
