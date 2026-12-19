#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_free_data @ 0x3befb0

void thunk_0x3befb0__0x3befb0(void);
void thunk_0x3befb0__0x3befb0(void)

{
  lift_icall((void *)&PTR_png_free_data_00bb3068);
  return;
}


static lift_fn_register lift_reg_thunk_0x3befb0(0x2befb0UL, (void *)static_cast<void (*)()>(&thunk_0x3befb0__0x3befb0));
