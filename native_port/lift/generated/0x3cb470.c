#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_mem_init @ 0x3cb470

void thunk_0x3cb470__0x3cb470(void);
void thunk_0x3cb470__0x3cb470(void)

{
  lift_icall((void *)&PTR_jpeg_mem_init_00bb92c8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cb470(0x2cb470UL, (void *)static_cast<void (*)()>(&thunk_0x3cb470__0x3cb470));
