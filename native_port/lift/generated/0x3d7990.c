#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_create_read_struct_2 @ 0x3d7990

void thunk_0x3d7990__0x3d7990(void);
void thunk_0x3d7990__0x3d7990(void)

{
  lift_icall((void *)&PTR_png_create_read_struct_2_00bbf558);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d7990(0x2d7990UL, (void *)static_cast<void (*)()>(&thunk_0x3d7990__0x3d7990));
