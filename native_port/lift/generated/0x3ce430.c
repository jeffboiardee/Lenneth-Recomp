#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3ce430 @ 0x3ce430

void thunk_0x3ce430(void)

{
  lift_icall((void *)&PTR_jround_up_00bbaaa8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ce430(0x2ce430UL, (void *)static_cast<void (*)()>(&thunk_0x3ce430));
