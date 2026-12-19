#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_calc_output_dimensions @ 0x3c0fa0

void thunk_0x3c0fa0__0x3c0fa0(void);
void thunk_0x3c0fa0__0x3c0fa0(void)

{
  lift_icall((void *)&PTR_jpeg_calc_output_dimensions_00bb4060);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c0fa0(0x2c0fa0UL, (void *)static_cast<void (*)()>(&thunk_0x3c0fa0__0x3c0fa0));
