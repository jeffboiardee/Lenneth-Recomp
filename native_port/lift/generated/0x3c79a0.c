#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_mem_term @ 0x3c79a0

void thunk_0x3c79a0__0x3c79a0(void);
void thunk_0x3c79a0__0x3c79a0(void)

{
  lift_icall((void *)&PTR_jpeg_mem_term_00bb7560);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c79a0(0x2c79a0UL, (void *)static_cast<void (*)()>(&thunk_0x3c79a0__0x3c79a0));
