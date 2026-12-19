#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" long thunk_0x3d18d0(...);
// thunk_0x3d18d0 @ 0x3d18d0

void thunk_0x3d18d0(void)

{
  lift_icall((void *)&PTR_atitc_decode_00bbc4f8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d18d0(0x2d18d0UL, (void *)static_cast<void (*)()>(&thunk_0x3d18d0));
