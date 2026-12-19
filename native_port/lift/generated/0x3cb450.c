#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_d_post_controller @ 0x3cb450

void thunk_0x3cb450__0x3cb450(void);
void thunk_0x3cb450__0x3cb450(void)

{
  lift_icall((void *)&PTR_jinit_d_post_controller_00bb92b8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cb450(0x2cb450UL, (void *)static_cast<void (*)()>(&thunk_0x3cb450__0x3cb450));
