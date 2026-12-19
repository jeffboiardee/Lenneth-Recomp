#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_destroy_png_struct @ 0x3c8b70

void thunk_0x3c8b70__0x3c8b70(void);
void thunk_0x3c8b70__0x3c8b70(void)

{
  lift_icall((void *)&PTR_png_destroy_png_struct_00bb7e48);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c8b70(0x2c8b70UL, (void *)static_cast<void (*)()>(&thunk_0x3c8b70__0x3c8b70));
