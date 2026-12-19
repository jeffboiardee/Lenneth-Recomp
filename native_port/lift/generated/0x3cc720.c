#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" long thunk_0x3cc720(...);
// thunk_0x3cc720 @ 0x3cc720

void thunk_0x3cc720(void)

{
  lift_icall((void *)&PTR___cxa_begin_catch_00bb9c20);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cc720(0x2cc720UL, (void *)static_cast<void (*)()>(&thunk_0x3cc720));
