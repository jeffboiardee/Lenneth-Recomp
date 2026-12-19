#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_malloc_warn @ 0x3c6050

void thunk_0x3c6050__0x3c6050(void);
void thunk_0x3c6050__0x3c6050(void)

{
  lift_icall((void *)&PTR_png_malloc_warn_00bb68b8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c6050(0x2c6050UL, (void *)static_cast<void (*)()>(&thunk_0x3c6050__0x3c6050));
