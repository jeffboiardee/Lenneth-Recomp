#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_arith_decoder @ 0x3b5650

void thunk_0x3b5650__0x3b5650(void);
void thunk_0x3b5650__0x3b5650(void)

{
  lift_icall((void *)&PTR_jinit_arith_decoder_00bae3b8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b5650(0x2b5650UL, (void *)static_cast<void (*)()>(&thunk_0x3b5650__0x3b5650));
