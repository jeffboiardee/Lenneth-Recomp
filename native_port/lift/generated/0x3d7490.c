#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x3d7490

void __thiscall thunk_0x3d7490(void)

{
  lift_icall((void *)&PTR_init_00bbf2d8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d7490(0x2d7490UL, (void *)static_cast<void (*)()>(&thunk_0x3d7490));
