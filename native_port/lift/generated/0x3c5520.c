#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_realloc_array @ 0x3c5520

void thunk_0x3c5520__0x3c5520(void);
void thunk_0x3c5520__0x3c5520(void)

{
  lift_icall((void *)&PTR_png_realloc_array_00bb6320);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c5520(0x2c5520UL, (void *)static_cast<void (*)()>(&thunk_0x3c5520__0x3c5520));
