#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_alloc_quant_table @ 0x3d6cc0

void thunk_0x3d6cc0__0x3d6cc0(void);
void thunk_0x3d6cc0__0x3d6cc0(void)

{
  lift_icall((void *)&PTR_jpeg_alloc_quant_table_00bbeef0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d6cc0(0x2d6cc0UL, (void *)static_cast<void (*)()>(&thunk_0x3d6cc0__0x3d6cc0));
