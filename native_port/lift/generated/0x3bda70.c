#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_get_bit_depth @ 0x3bda70

void thunk_0x3bda70__0x3bda70(void);
void thunk_0x3bda70__0x3bda70(void)

{
  lift_icall((void *)&PTR_png_get_bit_depth_00bb25c8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bda70(0x2bda70UL, (void *)static_cast<void (*)()>(&thunk_0x3bda70__0x3bda70));
