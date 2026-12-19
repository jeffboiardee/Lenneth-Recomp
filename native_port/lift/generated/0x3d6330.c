#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3d6330 @ 0x3d6330

void thunk_0x3d6330(void)

{
  lift_icall((void *)&PTR_FT_List_Find_00bbea28);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d6330(0x2d6330UL, (void *)static_cast<void (*)()>(&thunk_0x3d6330));
