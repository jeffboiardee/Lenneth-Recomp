#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_d_main_controller @ 0x3c2150

void thunk_0x3c2150__0x3c2150(void);
void thunk_0x3c2150__0x3c2150(void)

{
  lift_icall((void *)&PTR_jinit_d_main_controller_00bb4938);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c2150(0x2c2150UL, (void *)static_cast<void (*)()>(&thunk_0x3c2150__0x3c2150));
