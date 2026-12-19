#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_get_io_ptr @ 0x3b9490

void thunk_0x3b9490__0x3b9490(void);
void thunk_0x3b9490__0x3b9490(void)

{
  lift_icall((void *)&PTR_png_get_io_ptr_00bb02d8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b9490(0x2b9490UL, (void *)static_cast<void (*)()>(&thunk_0x3b9490__0x3b9490));
