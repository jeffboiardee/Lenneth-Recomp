#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// inflate @ 0x3c1f90

void thunk_0x3c1f90__0x3c1f90(void);
void thunk_0x3c1f90__0x3c1f90(void)

{
  lift_icall((void *)&PTR_inflate_00bb4858);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c1f90(0x2c1f90UL, (void *)static_cast<void (*)()>(&thunk_0x3c1f90__0x3c1f90));
