#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_create_read_struct @ 0x3be720

void thunk_0x3be720__0x3be720(void);
void thunk_0x3be720__0x3be720(void)

{
  lift_icall((void *)&PTR_png_create_read_struct_00bb2c20);
  return;
}


static lift_fn_register lift_reg_thunk_0x3be720(0x2be720UL, (void *)static_cast<void (*)()>(&thunk_0x3be720__0x3be720));
