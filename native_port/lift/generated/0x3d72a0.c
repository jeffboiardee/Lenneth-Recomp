#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3d72a0 @ 0x3d72a0

void thunk_0x3d72a0(void)

{
  lift_icall((void *)&PTR_ft_glyphslot_free_bitmap_00bbf1e0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d72a0(0x2d72a0UL, (void *)static_cast<void (*)()>(&thunk_0x3d72a0));
