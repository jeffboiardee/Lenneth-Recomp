#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x405cf4

/* ss_Player_init() */

void ss_Player_init(void)

{
  lift_icall((void *)&PTR_init_00bae968);
  return;
}


static lift_fn_register lift_reg_ss_Player_init(0x305cf4UL, (void *)static_cast<void (*)()>(&ss_Player_init));
