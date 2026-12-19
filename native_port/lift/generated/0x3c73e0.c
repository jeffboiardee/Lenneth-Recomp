#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3c73e0 @ 0x3c73e0

void thunk_0x3c73e0(void)

{
  lift_icall((void *)&PTR___vsprintf_chk_00bb7280);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c73e0(0x2c73e0UL, (void *)static_cast<void (*)()>(&thunk_0x3c73e0));
