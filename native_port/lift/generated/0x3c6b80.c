#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" long thunk_0x3c6b80(...);
// thunk_0x3c6b80 @ 0x3c6b80

void thunk_0x3c6b80(void)

{
  lift_icall((void *)&PTR_s3tc_decode_00bb6e50);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c6b80(0x2c6b80UL, (void *)static_cast<void (*)()>(&thunk_0x3c6b80));
