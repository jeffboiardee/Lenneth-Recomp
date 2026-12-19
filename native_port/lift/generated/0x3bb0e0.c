#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_alloc_huff_table @ 0x3bb0e0

void thunk_0x3bb0e0__0x3bb0e0(void);
void thunk_0x3bb0e0__0x3bb0e0(void)

{
  lift_icall((void *)&PTR_jpeg_alloc_huff_table_00bb1100);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bb0e0(0x2bb0e0UL, (void *)static_cast<void (*)()>(&thunk_0x3bb0e0__0x3bb0e0));
