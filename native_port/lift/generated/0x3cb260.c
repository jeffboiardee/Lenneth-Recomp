#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// finalize @ 0x3cb260

void thunk_0x3cb260(void)

{
  lift_icall((void *)&PTR_finalize_00bb91c0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cb260(0x2cb260UL, (void *)static_cast<void (*)()>(&thunk_0x3cb260));
