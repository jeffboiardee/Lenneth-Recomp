#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3bc350 @ 0x3bc350

void thunk_0x3bc350(void)

{
  lift_icall((void *)&PTR_etc1_decode_image_00bb1a38);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bc350(0x2bc350UL, (void *)static_cast<void (*)()>(&thunk_0x3bc350));
