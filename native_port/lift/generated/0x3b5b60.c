#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_d_coef_controller @ 0x3b5b60

void thunk_0x3b5b60__0x3b5b60(void);
void thunk_0x3b5b60__0x3b5b60(void)

{
  lift_icall((void *)&PTR_jinit_d_coef_controller_00bae640);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b5b60(0x2b5b60UL, (void *)static_cast<void (*)()>(&thunk_0x3b5b60__0x3b5b60));
