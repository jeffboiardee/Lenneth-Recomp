#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_master_decompress @ 0x3c8d00

void thunk_0x3c8d00__0x3c8d00(void);
void thunk_0x3c8d00__0x3c8d00(void)

{
  lift_icall((void *)&PTR_jinit_master_decompress_00bb7f10);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c8d00(0x2c8d00UL, (void *)static_cast<void (*)()>(&thunk_0x3c8d00__0x3c8d00));
