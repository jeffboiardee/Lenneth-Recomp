#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// convertAI88ToFormat @ 0x3bc450

void thunk_0x3bc450(void)

{
  lift_icall((void *)&PTR_convertAI88ToFormat_00bb1ab8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bc450(0x2bc450UL, (void *)static_cast<void (*)()>(&thunk_0x3bc450));
