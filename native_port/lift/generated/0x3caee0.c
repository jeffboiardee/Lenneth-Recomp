#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_merged_upsampler @ 0x3caee0

void thunk_0x3caee0__0x3caee0(void);
void thunk_0x3caee0__0x3caee0(void)

{
  lift_icall((void *)&PTR_jinit_merged_upsampler_00bb9000);
  return;
}


static lift_fn_register lift_reg_thunk_0x3caee0(0x2caee0UL, (void *)static_cast<void (*)()>(&thunk_0x3caee0__0x3caee0));
