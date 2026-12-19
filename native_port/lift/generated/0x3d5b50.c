#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3d5b50 @ 0x3d5b50

void thunk_0x3d5b50(void)

{
  lift_icall((void *)&PTR_FT_List_Remove_00bbe638);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d5b50(0x2d5b50UL, (void *)static_cast<void (*)()>(&thunk_0x3d5b50));
