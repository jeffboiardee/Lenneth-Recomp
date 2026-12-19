#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_malloc_array @ 0x3bac70

void thunk_0x3bac70__0x3bac70(void);
void thunk_0x3bac70__0x3bac70(void)

{
  lift_icall((void *)&PTR_png_malloc_array_00bb0ec8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bac70(0x2bac70UL, (void *)static_cast<void (*)()>(&thunk_0x3bac70__0x3bac70));
