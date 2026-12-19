#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3c0920 @ 0x3c0920

void thunk_0x3c0920(void)

{
  lift_icall((void *)&PTR_etc1_decode_block_00bb3d20);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c0920(0x2c0920UL, (void *)static_cast<void (*)()>(&thunk_0x3c0920));
