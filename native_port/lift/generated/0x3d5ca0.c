#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x3d5ca0

void __thiscall thunk_0x3d5ca0(FileUtils *self)

{
  lift_icall((void *)&PTR_init_00bbe6e0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d5ca0(0x2d5ca0UL, (void *)static_cast<void (*)(FileUtils *)>(&thunk_0x3d5ca0));
