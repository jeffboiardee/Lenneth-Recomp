#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_huff_decoder @ 0x3c5ac0

void thunk_0x3c5ac0__0x3c5ac0(void);
void thunk_0x3c5ac0__0x3c5ac0(void)

{
  lift_icall((void *)&PTR_jinit_huff_decoder_00bb65f0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c5ac0(0x2c5ac0UL, (void *)static_cast<void (*)()>(&thunk_0x3c5ac0__0x3c5ac0));
