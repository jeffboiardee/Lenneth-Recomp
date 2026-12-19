#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_color_deconverter @ 0x3cd920

void thunk_0x3cd920__0x3cd920(void);
void thunk_0x3cd920__0x3cd920(void)

{
  lift_icall((void *)&PTR_jinit_color_deconverter_00bba520);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cd920(0x2cd920UL, (void *)static_cast<void (*)()>(&thunk_0x3cd920__0x3cd920));
