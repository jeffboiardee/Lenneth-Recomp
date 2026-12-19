#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_as_unknown @ 0x3ca030

void thunk_0x3ca030__0x3ca030(void);
void thunk_0x3ca030__0x3ca030(void)

{
  lift_icall((void *)&PTR_png_handle_as_unknown_00bb88a8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ca030(0x2ca030UL, (void *)static_cast<void (*)()>(&thunk_0x3ca030__0x3ca030));
