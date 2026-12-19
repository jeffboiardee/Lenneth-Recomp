#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// supportsMapBuffer @ 0x3b8680

void __thiscall thunk_0x3b8680(Configuration *self)

{
  lift_icall((void *)&PTR_supportsMapBuffer_00bafbd0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b8680(0x2b8680UL, (void *)static_cast<void (*)(Configuration *)>(&thunk_0x3b8680));
